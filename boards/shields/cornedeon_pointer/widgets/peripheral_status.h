#pragma once

#include <lvgl.h>
#include <zephyr/kernel.h>

struct widget_peripheral_status {
    sys_snode_t node;
    lv_obj_t *obj;
    lv_obj_t *labels[CONFIG_ZMK_SPLIT_BLE_CENTRAL_PERIPHERALS];
    uint8_t battery_levels[CONFIG_ZMK_SPLIT_BLE_CENTRAL_PERIPHERALS];
    bool is_connected[CONFIG_ZMK_SPLIT_BLE_CENTRAL_PERIPHERALS];
    struct bt_conn *conns[CONFIG_ZMK_SPLIT_BLE_CENTRAL_PERIPHERALS];
};

int widget_peripheral_status_init(struct widget_peripheral_status *widget, lv_obj_t *parent);
lv_obj_t *widget_peripheral_status_obj(struct widget_peripheral_status *widget);
