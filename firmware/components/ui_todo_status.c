#include "ui_todo_status.h"

/* T is transparent, B is the black fill, W is the opaque white outline.
 * True-color alpha keeps both colors in one image without a decoder palette. */
#if LV_COLOR_DEPTH == 1
#define T 0x00, 0x00
#define B 0x00, 0xff
#define W 0x01, 0xff
#elif LV_COLOR_DEPTH == 8
#define T 0x00, 0x00
#define B 0x00, 0xff
#define W 0xff, 0xff
#elif LV_COLOR_DEPTH == 16
#define T 0x00, 0x00, 0x00
#define B 0x00, 0x00, 0xff
#define W 0xff, 0xff, 0xff
#else
#define T 0x00, 0x00, 0x00, 0x00
#define B 0x00, 0x00, 0x00, 0xff
#define W 0xff, 0xff, 0xff, 0xff
#endif

static const LV_ATTRIBUTE_MEM_ALIGN uint8_t wifi_pixels[] = {
    T, T, T, W, W, W, W, T, T, T,
    T, W, W, B, B, B, B, W, W, T,
    W, B, B, W, W, W, W, B, B, W,
    W, B, W, T, W, W, T, W, B, W,
    T, W, T, W, B, B, W, T, W, T,
    T, T, W, B, W, W, B, W, T, T,
    T, T, T, W, W, W, W, T, T, T,
    T, T, T, W, B, B, W, T, T, T,
    T, T, T, W, B, B, W, T, T, T,
    T, T, T, T, W, W, T, T, T, T,
};
static const LV_ATTRIBUTE_MEM_ALIGN uint8_t moon_pixels[] = {
    T, T, T, T, W, T, T, T, T, T, T, T,
    T, T, T, W, B, W, T, T, T, T, T, T,
    T, T, W, B, B, W, T, T, T, T, T, T,
    T, W, B, B, W, T, T, T, T, T, T, T,
    W, B, B, B, W, T, T, T, T, T, T, T,
    W, B, B, B, W, T, T, T, T, T, T, T,
    W, B, B, B, B, W, T, T, T, T, W, T,
    W, B, B, B, B, B, W, W, W, W, B, W,
    T, W, B, B, B, B, B, B, B, B, B, W,
    T, T, W, B, B, B, B, B, B, B, W, T,
    T, T, T, W, B, B, B, B, B, W, T, T,
    T, T, T, T, W, W, W, W, W, T, T, T,
};
#undef T
#undef B
#undef W

static const lv_img_dsc_t wifi_image = {
    .header = {.cf = LV_IMG_CF_TRUE_COLOR_ALPHA, .w = 10, .h = 10},
    .data_size = sizeof(wifi_pixels),
    .data = wifi_pixels,
};
static const lv_img_dsc_t moon_image = {
    .header = {.cf = LV_IMG_CF_TRUE_COLOR_ALPHA, .w = 12, .h = 12},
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
    lv_obj_set_style_bg_opa(*slot, LV_OPA_TRANSP, LV_PART_MAIN);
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
