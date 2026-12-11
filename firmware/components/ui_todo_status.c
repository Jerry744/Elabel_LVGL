#include "ui_todo_status.h"

/* Shared 1-bit alpha assets. Each row is padded to two bytes. */
static const uint8_t wifi_pixels[] = {
    0x00, 0x00,
    0x3f, 0x00,
    0xc0, 0xc0,
    0x00, 0x00,
    0x1e, 0x00,
    0x21, 0x00,
    0x00, 0x00,
    0x0c, 0x00,
    0x0c, 0x00,
    0x00, 0x00,
};
static const uint8_t moon_pixels[] = {
    0x00, 0x00,
    0x18, 0x00,
    0x30, 0x00,
    0x70, 0x00,
    0x70, 0x00,
    0xf0, 0x00,
    0xf8, 0x00,
    0x7c, 0x00,
    0x7f, 0x20,
    0x3f, 0xc0,
    0x1f, 0x80,
    0x00, 0x00,
};
static const lv_img_dsc_t wifi_image = {
    .header = {.cf = LV_IMG_CF_ALPHA_1BIT, .w = 10, .h = 10},
    .data_size = sizeof(wifi_pixels),
    .data = wifi_pixels,
};
static const lv_img_dsc_t moon_image = {
    .header = {.cf = LV_IMG_CF_ALPHA_1BIT, .w = 12, .h = 12},
    .data_size = sizeof(moon_pixels),
    .data = moon_pixels,
};

static lv_obj_t *wifi_icon;
static lv_obj_t *moon_icon;

static void clear_icon_slot(lv_event_t *event)
{
    lv_obj_t **slot = lv_event_get_user_data(event);
    *slot = NULL;
}

static bool set_icon(lv_obj_t *screen, lv_obj_t **slot, const lv_img_dsc_t *image,
                     lv_coord_t x, lv_coord_t y, bool visible)
{
    if (!visible) {
        if (*slot) lv_obj_del(*slot);
        return true;
    }
    if (*slot) return true;

    *slot = lv_img_create(screen);
    if (!*slot) return false;
    lv_obj_add_event_cb(*slot, clear_icon_slot, LV_EVENT_DELETE, slot);
    lv_img_set_src(*slot, image);
    /* The opaque backing keeps the glyph legible over a selected row. */
    lv_obj_set_style_bg_color(*slot, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(*slot, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_img_recolor(*slot, lv_color_black(), LV_PART_MAIN);
    lv_obj_align(*slot, LV_ALIGN_TOP_RIGHT, x, y);
    return true;
}

bool ui_todo_status_set(lv_obj_t *screen, bool syncing, bool sleeping)
{
    /* Keep both slots on the visible side of the Todo progress rail. */
    const bool wifi_ready = set_icon(screen, &wifi_icon, &wifi_image, -50, 2, syncing);
    const bool moon_ready = set_icon(screen, &moon_icon, &moon_image, -34, 1, sleeping);
    return wifi_ready && moon_ready;
}
