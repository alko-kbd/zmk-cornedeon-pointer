#include <lvgl.h>
#include <zephyr/kernel.h>

struct widget_layer_status {
    sys_snode_t node;
    lv_obj_t *obj;
    lv_obj_t *label;
};

struct layer_status_state {
    uint8_t index;
    const char *label;
};

int widget_layer_status_init(struct widget_layer_status *widget, lv_obj_t *parent);
lv_obj_t *widget_layer_status_obj(struct widget_layer_status *widget);
