#include <zephyr/kernel.h>
#include <zephyr/drivers/display.h>
#include <lvgl.h>
#include <zmk/display.h>

#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(status_screen, CONFIG_ZMK_LOG_LEVEL);

// Patch zephyr/modules/lvgl/lvgl_display_mono.c
// for disable blanking on update some widgets
// void lvgl_flush_cb_mono(
// ...
// if (is_epd && !data->blanking_on && !is_last) {
// ...
// if (is_epd && is_last && data->blanking_on) {
// ...

static lv_obj_t *screen;

#if IS_ENABLED(CONFIG_ZMK_WIDGET_BATTERY_STATUS)
#include <zmk/display/widgets/battery_status.h>
static struct zmk_widget_battery_status battery_widget;
#endif

#if IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)

#if IS_ENABLED(CONFIG_ZMK_WIDGET_OUTPUT_STATUS)
#include <zmk/display/widgets/output_status.h>
static struct zmk_widget_output_status output_widget;
#endif

#if IS_ENABLED(CONFIG_WIDGET_PERIPHERAL_STATUS)
#include "widgets/peripheral_status.h"
static struct widget_peripheral_status peripheral_widget;
#endif

#if IS_ENABLED(CONFIG_ZMK_WIDGET_LAYER_STATUS)
#include <zmk/display/widgets/layer_status.h>
static struct zmk_widget_layer_status layer_widget;
#endif

#if IS_ENABLED(CONFIG_WIDGET_LAYER_STATUS)
#include "widgets/layer_status.h"
static struct widget_layer_status layer_widget;
#endif

#if IS_ENABLED(CONFIG_ZMK_HID_INDICATORS) && IS_ENABLED(CONFIG_WIDGET_HID_INDICATORS_STATUS)
#include "widgets/hid_indicators_status.h"
static struct widget_hid_indicators_status indicators_widget;
#endif

#endif

// Screen edge offsets
#define EDGE_OFFSET_X 0
#define EDGE_OFFSET_Y 0

#define FONT_SMALL &lv_font_montserrat_12
#define FONT_MEDIUM &lv_font_montserrat_14
#define FONT_LARGE &lv_font_montserrat_16

lv_obj_t *zmk_display_status_screen(void) {
    LOG_INF("init");

    screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_text_color(screen, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);

    // Top flex container
    lv_obj_t *top = lv_obj_create(screen);
    lv_obj_set_width(top, lv_pct(100));
    lv_obj_set_height(top, LV_SIZE_CONTENT);
    lv_obj_set_style_pad_all(top, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(top, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(top, 0, LV_PART_MAIN);
    // Vertical flow
    lv_obj_set_flex_flow(top, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(top, 3, LV_PART_MAIN);
    // Top left align
    lv_obj_set_flex_align(top,
                          LV_FLEX_ALIGN_START,  // vertical: START, CENTER, END, SPACE_BETWEEN
                          LV_FLEX_ALIGN_CENTER, // horisontal: START, CENTER, END
                          LV_FLEX_ALIGN_START   // multi-row wrap
    );

#if IS_ENABLED(CONFIG_ZMK_WIDGET_BATTERY_STATUS)
    zmk_widget_battery_status_init(&battery_widget, top);
    lv_obj_t *battery_obj = zmk_widget_battery_status_obj(&battery_widget);
    lv_obj_set_style_text_font(battery_obj, FONT_SMALL, LV_PART_MAIN);
    lv_obj_set_width(battery_obj, lv_pct(100));
    lv_obj_set_style_text_align(battery_obj, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(battery_obj, LV_ALIGN_CENTER, 0, 0);
#endif

#if IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)

#if IS_ENABLED(CONFIG_WIDGET_PERIPHERAL_STATUS)
    widget_peripheral_status_init(&peripheral_widget, top);
    lv_obj_t *peripheral_obj = widget_peripheral_status_obj(&peripheral_widget);
    lv_obj_set_style_text_font(peripheral_obj, FONT_SMALL, LV_PART_MAIN);
#endif

#if IS_ENABLED(CONFIG_ZMK_WIDGET_OUTPUT_STATUS)
    zmk_widget_output_status_init(&output_widget, top);
    lv_obj_t *output_obj = zmk_widget_output_status_obj(&output_widget);
    lv_obj_set_style_text_font(output_obj, FONT_SMALL, LV_PART_MAIN);
#endif

#if IS_ENABLED(CONFIG_ZMK_WIDGET_LAYER_STATUS) || IS_ENABLED(CONFIG_WIDGET_LAYER_STATUS)
#if IS_ENABLED(CONFIG_ZMK_WIDGET_LAYER_STATUS)
    zmk_widget_layer_status_init(&layer_widget, screen);
    lv_obj_t *layer_obj = zmk_widget_layer_status_obj(&layer_widget);
#else
    widget_layer_status_init(&layer_widget, screen);
    lv_obj_t *layer_obj = widget_layer_status_obj(&layer_widget);
#endif
    lv_obj_align(layer_obj, LV_ALIGN_CENTER, 0, 12);
    lv_obj_set_style_text_font(layer_obj, FONT_MEDIUM, LV_PART_MAIN);
#endif

#if IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL) && IS_ENABLED(CONFIG_ZMK_HID_INDICATORS) &&          \
    IS_ENABLED(CONFIG_WIDGET_HID_INDICATORS_STATUS)
    widget_hid_indicators_status_init(&indicators_widget, screen, FONT_SMALL);
    lv_obj_t *indicators_obj = widget_hid_indicators_status_obj(&indicators_widget);
    lv_obj_align(indicators_obj, LV_ALIGN_BOTTOM_MID, 0, -EDGE_OFFSET_Y);
#endif

#endif

    return screen;
}