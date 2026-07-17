#include "scr_settings.h"
#include "scr_home.h"
#include "scr_system.h"
#include "screens.h"
#include "ui.h"
#include "bsp_display.h"
#include "esp_log.h"

static const char *TAG = "scr_settings";

static lv_obj_t *slider_brightness = NULL;
static lv_obj_t *lbl_brightness    = NULL;
static lv_obj_t *sw_timeout        = NULL;

#define DEFAULT_BRIGHTNESS 80

static void on_brightness_changed(lv_event_t *e)
{
    (void)e;
    int val = lv_slider_get_value(slider_brightness);
    bsp_display_set_brightness(val);
    char buf[16];
    snprintf(buf, sizeof(buf), "%d%%", val);
    lv_label_set_text(lbl_brightness, buf);
}

static void on_swipe(lv_event_t *e)
{
    (void)e;
    lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
    if (dir == LV_DIR_LEFT)  ui_screens_navigate(SCREEN_HOME);
    if (dir == LV_DIR_RIGHT) ui_screens_navigate(SCREEN_SYSTEM);
}

void scr_settings_restore_defaults(void)
{
    lv_slider_set_value(slider_brightness, DEFAULT_BRIGHTNESS, LV_ANIM_OFF);
    bsp_display_set_brightness(DEFAULT_BRIGHTNESS);
    char buf[16];
    snprintf(buf, sizeof(buf), "%d%%", DEFAULT_BRIGHTNESS);
    lv_label_set_text(lbl_brightness, buf);
    lv_obj_clear_state(sw_timeout, LV_STATE_CHECKED);
}

void scr_settings_prepare(void)
{
    /* Título */
    lv_obj_t *title = lv_label_create(ui_scrSettings);
    lv_label_set_text(title, "Ajustes");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_16, 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);

    /* Slider de brillo */
    lv_obj_t *lbl_br_title = lv_label_create(ui_scrSettings);
    lv_label_set_text(lbl_br_title, "Brillo");
    lv_obj_align(lbl_br_title, LV_ALIGN_TOP_MID, 0, 50);

    slider_brightness = lv_slider_create(ui_scrSettings);
    lv_slider_set_range(slider_brightness, 10, 100);
    lv_slider_set_value(slider_brightness, DEFAULT_BRIGHTNESS, LV_ANIM_OFF);
    lv_obj_set_width(slider_brightness, 130);
    lv_obj_align(slider_brightness, LV_ALIGN_TOP_MID, 0, 75);
    lv_obj_add_event_cb(slider_brightness, on_brightness_changed,
                        LV_EVENT_VALUE_CHANGED, NULL);

    lbl_brightness = lv_label_create(ui_scrSettings);
    char buf[16];
    snprintf(buf, sizeof(buf), "%d%%", DEFAULT_BRIGHTNESS);
    lv_label_set_text(lbl_brightness, buf);
    lv_obj_align(lbl_brightness, LV_ALIGN_TOP_MID, 0, 115);

    /* Switch timeout */
    lv_obj_t *lbl_sw = lv_label_create(ui_scrSettings);
    lv_label_set_text(lbl_sw, "Timeout pantalla");
    lv_obj_align(lbl_sw, LV_ALIGN_TOP_MID, 0, 155);

    sw_timeout = lv_switch_create(ui_scrSettings);
    lv_obj_align(sw_timeout, LV_ALIGN_TOP_MID, 0, 180);

    /* Fecha y hora de compilación */
    lv_obj_t *lbl_build = lv_label_create(ui_scrSettings);
    char build_buf[48];
    snprintf(build_buf, sizeof(build_buf), "Build: %s %s", __DATE__, __TIME__);
    lv_label_set_text(lbl_build, build_buf);
    lv_obj_set_style_text_font(lbl_build, &lv_font_montserrat_16, 0);
    lv_obj_align(lbl_build, LV_ALIGN_BOTTOM_MID, 0, -10);

    /* Swipe */
    lv_obj_add_event_cb(ui_scrSettings, on_swipe, LV_EVENT_GESTURE, NULL);

    /* Boton fisico hint */
    lv_obj_t *hint = lv_label_create(ui_scrSettings);
    lv_label_set_text(hint, "[boton = defaults]");
    lv_obj_align(hint, LV_ALIGN_TOP_MID, 0, 225);
}

void scr_settings_init(void)
{
    bsp_display_set_brightness(lv_slider_get_value(slider_brightness));
    ESP_LOGD(TAG, "init");
}

void scr_settings_uninit(void)
{
    ESP_LOGD(TAG, "uninit");
}

void scr_settings_step(void) { }
