#include <zephyr/kernel.h>
#include <zmk/display.h>
#include <zmk/keymap.h>
#include <zmk/events/layer_state_changed.h>
#include <lvgl.h>

#include "layer_status.h"

#include <zephyr/logging/log.h>
LOG_MODULE_DECLARE(status_screen_layer, CONFIG_ZMK_LOG_LEVEL);

static struct widget_layer_status *_widget;

static void layer_status_update_cb(struct layer_status_state state) {
    char text[16] = {};
    if (state.label == NULL || strlen(state.label) == 0) {
        snprintf(text, sizeof(text), "Layer %i", state.index);
    } else {
        snprintf(text, sizeof(text), "%s", state.label);
    }
    lv_label_set_text(_widget->label, text);
}

static struct layer_status_state layer_status_get_state(const zmk_event_t *eh) {
    uint8_t index = zmk_keymap_highest_layer_active();
    return (struct layer_status_state){.index = index, .label = zmk_keymap_layer_name(index)};
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_layer_status_listener, struct layer_status_state, 
    layer_status_update_cb, layer_status_get_state);

ZMK_SUBSCRIPTION(widget_layer_status_listener, zmk_layer_state_changed);


int widget_layer_status_init(struct widget_layer_status *widget, lv_obj_t *parent) {
    lv_obj_t *obj = lv_obj_create(parent);
    lv_obj_set_width(obj, lv_pct(100));
    lv_obj_set_height(obj, LV_SIZE_CONTENT);
    widget->obj = obj;

    lv_obj_t *lbl = lv_label_create(obj);
    lv_label_set_long_mode(lbl, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(lbl, lv_pct(100));
    lv_obj_set_style_text_align(lbl, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(lbl, LV_ALIGN_CENTER, 0, 0);
    widget->label = lbl;

    _widget = widget;
    widget_layer_status_listener_init();
    return 0;
}

lv_obj_t *widget_layer_status_obj(struct widget_layer_status *widget) {
    return widget->obj;
}
