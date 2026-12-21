
#include <zephyr/kernel.h>
#include <zmk/display.h>
#include <zmk/events/hid_indicators_changed.h>
#include <zmk/events/keycode_state_changed.h>
#include <zmk/hid.h>
#include <zmk/hid_indicators.h>
#include <lvgl.h>
#include <string.h>
#include <dt-bindings/zmk/modifiers.h>

#include "hid_indicators_status.h"

#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(status_screen_indicators, CONFIG_ZMK_LOG_LEVEL);


#define ZMK_LED_NUMLOCK_BIT BIT(0)
#define ZMK_LED_CAPSLOCK_BIT BIT(1)
#define ZMK_LED_SCROLLLOCK_BIT BIT(2)

static struct widget_hid_indicators_status *_widget;

struct hid_indicators_status_state {
    zmk_hid_indicators_t indicators;
};

// Callback draw HID indicators (Num, Caps, Scroll)
static void hid_indicators_status_update_cb(struct hid_indicators_status_state state) {
    for (int i = 0; i < HID_INDICATORS_COUNT; i++) {
        lv_obj_t *lbl = _widget->labels[i];
        if (state.indicators & (1 << i)) {
            lv_obj_set_style_opa(lbl, LV_OPA_COVER, LV_PART_MAIN);
        } else {
            lv_obj_set_style_opa(lbl, LV_OPA_TRANSP, LV_PART_MAIN);
        }
    }
}

static struct hid_indicators_status_state hid_indicators_status_get_state(const zmk_event_t *eh) {
    return (struct hid_indicators_status_state){.indicators =
                                                    zmk_hid_indicators_get_current_profile()};
}

// Indicator listener
ZMK_DISPLAY_WIDGET_LISTENER(hid_indicators_status_listener, struct hid_indicators_status_state,
                            hid_indicators_status_update_cb, hid_indicators_status_get_state);
ZMK_SUBSCRIPTION(hid_indicators_status_listener, zmk_hid_indicators_changed);

int widget_hid_indicators_status_init(struct widget_hid_indicators_status *widget, 
    lv_obj_t *parent, const lv_font_t *font)
{
    lv_coord_t font_size = lv_font_get_line_height(font);
    lv_coord_t lbl_size = font_size+2;
    LOG_INF("init indicators:%d size:%d->%d", HID_INDICATORS_COUNT, font_size, lbl_size);

    lv_obj_t *obj = lv_obj_create(parent);
    lv_obj_set_style_text_font(obj, font, LV_PART_MAIN);
    lv_obj_set_width(obj, lv_pct(100));
    lv_obj_set_height(obj, LV_SIZE_CONTENT);
    lv_obj_align(obj, LV_ALIGN_CENTER, 2, 0);
    // Flex row
    lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_style_pad_column(obj, 4, LV_PART_MAIN);
    lv_obj_set_style_pad_row(obj, 2, LV_PART_MAIN);
    lv_obj_set_flex_align(obj, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    
    widget->obj = obj;    

    char *labels[HID_INDICATORS_COUNT] = {"1", "A", "S"};

    for (int i = 0; i < HID_INDICATORS_COUNT; i++) {
        // Label
        lv_obj_t *lbl = lv_label_create(obj);
        lv_label_set_text(lbl, labels[i]);
        lv_obj_set_width(lbl, lbl_size);
        lv_obj_set_height(lbl, lbl_size);       
        lv_obj_set_style_text_align(lbl, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN); 

        // Frame
        lv_obj_set_style_border_width(lbl, 1, LV_PART_MAIN);
        lv_obj_set_style_border_opa(lbl, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_radius(lbl, 0, LV_PART_MAIN);
        
        widget->labels[i] = lbl;
    }

    _widget = widget;
    hid_indicators_status_listener_init();
    return 0;
}

lv_obj_t *widget_hid_indicators_status_obj(struct widget_hid_indicators_status *widget) {
    return widget->obj;
}
