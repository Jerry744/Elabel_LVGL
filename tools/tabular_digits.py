#!/usr/bin/env python3
"""Build native LVGL Montserrat fonts with the source font's tabular digits."""

from argparse import ArgumentParser
import base64
import hashlib
import json
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory


ASSET = Path(__file__).with_name("montserrat_tnum.json")
SOURCE_HASH = "421f26b23e2be6b98373d32acd3cb2897b154d4bf0a77d26534ce476e4cbed53"
FONT_NAME = re.compile(r"lv_font_montserrat_(\d+)\.c")
ASCII_CMAP = r"\.range_start = 32, \.range_length = 95, \.glyph_id_start = 1,\s*\.unicode_list = NULL"
FIRST_DIGIT = 1 + ord("0") - 32
DIGIT_COUNT = 10
GLYPH_FIELDS = ("bitmap_index", "adv_w", "box_w", "box_h", "ofs_x", "ofs_y")


def array(source, name):
    return re.search(r"\b" + name + r"\[\] = \{\n(.*?)\n\};", source, re.S)[1]


def glyphs(source):
    return [
        [int(value) for value in re.findall(r"= (-?\d+)", row)]
        for row in re.findall(r"\{([^{}]+)\}", array(source, "glyph_dsc"))
    ]


def bitmap(source):
    return bytes(int(value, 16) for value in re.findall(r"0x([\da-fA-F]+)", array(source, "glyph_bitmap")))


def replace_array(source, name, contents):
    old = array(source, name)
    return source.replace(old, contents, 1)


def byte_rows(data, format_byte):
    return "\n".join("    " + ", ".join(map(format_byte, data[i:i+12])) + ","
                     for i in range(0, len(data), 12))


def patch_font(source, digits):
    if (not re.search(ASCII_CMAP, source) or ".bpp = 4," not in source
            or ".bitmap_format = 0," not in source or ".kern_classes = 1," not in source):
        raise ValueError("Expected the plain 4-bpp LVGL Montserrat font with an ASCII cmap and class kerning")

    descriptors = glyphs(source)
    begin, end = FIRST_DIGIT, FIRST_DIGIT + DIGIT_COUNT
    old_start = descriptors[begin][0]
    old_end = descriptors[end][0]
    old_bytes = bitmap(source)
    new_bytes = bytearray()

    # LVGL advances are stored in sixteenths of a pixel, while placement is
    # pixel-aligned. Use the middle proportional width as the target density.
    # Leave an ink gap where the original tabular cell had room for one.
    old_advances = sorted((glyph[1] + 8) // 16 for glyph in descriptors[begin:end])
    typical = (old_advances[4] + old_advances[5] + 1) // 2
    native = (digits[0][0][0] + 8) // 16
    widest = max(metrics[1] for metrics, _ in digits)
    cell = min(native, max(typical, widest + 1))
    shift = (native - cell + 1) // 2

    for index, (metrics, pixels) in enumerate(digits, begin):
        _, width, height, x, y = metrics
        if cell != native:
            x = max(0, min(x - shift, cell - width))
        descriptors[index] = [old_start + len(new_bytes), cell * 16, width, height, x, y]
        new_bytes.extend(base64.b64decode(pixels, validate=True))

    delta = len(new_bytes) - (old_end - old_start)
    for descriptor in descriptors[end:]:
        descriptor[0] += delta

    # Class zero has no kerning. Preserve every pair that involves no digits.
    for side in ("left", "right"):
        name = f"kern_{side}_class_mapping"
        classes = [int(value) for value in re.findall(r"\d+", array(source, name))]
        classes[begin:end] = [0] * DIGIT_COUNT
        source = replace_array(source, name, byte_rows(classes, str))

    source = replace_array(source, "glyph_dsc", "\n".join(
        "    {" + ", ".join(f".{key} = {value}" for key, value in zip(GLYPH_FIELDS, descriptor)) + "},"
        for descriptor in descriptors
    ))
    source = replace_array(source, "glyph_bitmap", byte_rows(
        old_bytes[:old_start] + new_bytes + old_bytes[old_end:], lambda value: f"0x{value:02x}"
    ))
    return ("/* Elabel: Montserrat tnum digits applied by tabular_digits.py. */\n"
            + source.replace('"../../lvgl.h"', '"lvgl.h"'))


def export_asset(ttf, converter):
    # FontTools and lv_font_conv are needed only to regenerate the checked-in digits.
    from fontTools.ttLib import TTFont

    if hashlib.sha256(ttf.read_bytes()).hexdigest() != SOURCE_HASH:
        raise ValueError("Use the pinned LVGL Montserrat-Medium.ttf")
    font = TTFont(ttf)
    gsub = font["GSUB"].table
    feature = next(entry.Feature for entry in gsub.FeatureList.FeatureRecord if entry.FeatureTag == "tnum")
    substitutions = {}
    for index in feature.LookupListIndex:
        for table in gsub.LookupList.Lookup[index].SubTable:
            substitutions.update(table.mapping)
    tabular = {codepoint: substitutions[font.getBestCmap()[codepoint]]
               for codepoint in range(ord("0"), ord("9") + 1)}
    assert len({font["hmtx"][glyph][0] for glyph in tabular.values()}) == 1
    for table in font["cmap"].tables:
        if table.isUnicode():
            table.cmap.update(tabular)

    with TemporaryDirectory() as directory:
        work = Path(directory)
        remapped_ttf = work / "Montserrat-tnum.ttf"
        font.save(remapped_ttf)
        result = {}
        for size in range(8, 49, 2):
            out = work / "digits.c"
            subprocess.run([converter, "--font", str(remapped_ttf), "-r", "0x30-0x39",
                            "--size", str(size), "--bpp", "4", "--format", "lvgl",
                            "--no-compress", "--no-prefilter", "--no-kerning", "-o", str(out)],
                           check=True)
            generated = out.read_text()
            descriptors = glyphs(generated)[1:]
            pixels = bitmap(generated)
            assert len(descriptors) == DIGIT_COUNT
            assert len({glyph[1] for glyph in descriptors}) == 1
            stops = [glyph[0] for glyph in descriptors[1:]] + [len(pixels)]
            result[str(size)] = [
                [metrics, base64.b64encode(pixels[start:stop]).decode("ascii")]
                for (start, *metrics), stop in zip(descriptors, stops)
            ]

    ASSET.write_text("{\n" + ",\n".join(
        f'  "{size}": [\n' + ",\n".join("    " + json.dumps(digit) for digit in digits) + "\n  ]"
        for size, digits in result.items()
    ) + "\n}\n")


def main():
    parser = ArgumentParser(description=__doc__)
    mode = parser.add_subparsers(dest="command", required=True)
    apply = mode.add_parser("apply")
    apply.add_argument("output", type=Path)
    apply.add_argument("sources", nargs="+", type=Path)
    export = mode.add_parser("export")
    export.add_argument("ttf", type=Path)
    export.add_argument("--converter", default="lv_font_conv")
    args = parser.parse_args()
    if args.command == "export":
        export_asset(args.ttf, args.converter)
        return

    assets = json.loads(ASSET.read_text())
    args.output.mkdir(parents=True, exist_ok=True)
    for source in args.sources:
        size = FONT_NAME.fullmatch(source.name)[1]
        generated = patch_font(source.read_text(), assets[size])
        output = args.output / source.name
        if not output.exists() or output.read_text() != generated:
            output.write_text(generated)


if __name__ == "__main__":
    main()
