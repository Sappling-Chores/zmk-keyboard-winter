#include <lvgl.h>
#include <zephyr/kernel.h>
#include <zmk/display.h>
#include <zmk/display/status_screen.h>
#include <zmk/event_manager.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/keymap.h>

#define NUM_LAYERS 3 /* must match the keymap */
#define SPACING 64   /* pixels between layer names */

static lv_obj_t *labels[3]; /* previous, current, next */

struct layer_state {
    uint8_t index;
};

static void set_x(void *obj, int32_t x) { lv_obj_set_x(obj, x); }

static void layer_update(struct layer_state s) {
    for (int i = 0; i < 3; i++) {
        int layer = (s.index + i - 1 + NUM_LAYERS) % NUM_LAYERS;
        const char *name = zmk_keymap_layer_name(zmk_keymap_layer_index_to_id(layer));
        lv_label_set_text(labels[i], name ? name : "?");

        int target = 34 + (i - 1) * SPACING;

        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, labels[i]);
        lv_anim_set_exec_cb(&a, set_x);
        lv_anim_set_values(&a, target + SPACING, target);
        lv_anim_set_duration(&a, 200);
        lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
        lv_anim_start(&a);
    }
}

static struct layer_state layer_get(const zmk_event_t *eh) {
    return (struct layer_state){.index = zmk_keymap_highest_layer_active()};
}

ZMK_DISPLAY_WIDGET_LISTENER(layer_widget, struct layer_state, layer_update, layer_get)
ZMK_SUBSCRIPTION(layer_widget, zmk_layer_state_changed);

lv_obj_t *zmk_display_status_screen(void) {
    lv_obj_t *screen = lv_obj_create(NULL);

    for (int i = 0; i < 3; i++) {
        labels[i] = lv_label_create(screen);
        lv_obj_set_width(labels[i], 60);
        lv_obj_set_y(labels[i], 10);
        lv_obj_set_style_text_align(labels[i], LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_style_text_font(labels[i], &lv_font_montserrat_12, 0);
    }

    layer_widget_init();
    return screen;
}
