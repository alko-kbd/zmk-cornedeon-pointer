#pragma once

#include <lvgl.h>
#include <zephyr/kernel.h>

#define HID_INDICATORS_COUNT 3

struct widget_hid_indicators_status {
    sys_snode_t node;
    lv_obj_t *obj;
    lv_obj_t *labels[HID_INDICATORS_COUNT];
};

int widget_hid_indicators_status_init(struct widget_hid_indicators_status *widget, lv_obj_t *parent, const lv_font_t *font);
lv_obj_t *widget_hid_indicators_status_obj(struct widget_hid_indicators_status *widget);
