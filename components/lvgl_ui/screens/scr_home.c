#include "scr_home.h"
#include "scr_system.h"
#include "scr_settings.h"
#include "screens.h"
#include "ui.h"
#include "bsp_battery.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "driver/temperature_sensor.h"

static const char *TAG = "scr_home";

static temperature_sensor_handle_t temp_handle = NULL;
static lv_obj_t   *arc_battery  = NULL;
static lv_obj_t   *lbl_battery  = NULL;
static lv_obj_t   *lbl_temp     = NULL;
static lv_obj_t   *lbl_uptime   = NULL;
static lv_obj_t   *lbl_status   = NULL;
static lv_timer_t *tmr_update   = NULL;

static void update_battery(void)
{
    float voltage = 0.0f; uint16_t raw = 0;
    bsp_battery_get_voltage(&voltage, &raw);
    int pct = (int)(((voltage - 3.0f) / 1.2f) * 100.0f);
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    lv_arc_set_value(arc_battery, pct);
    char buf[16];
    snprintf(buf, sizeof(buf), "%d%%", pct);
    lv_label_set_text(lbl_battery, buf);
    lv_color_t color;
    if (pct > 50)      color = lv_color_make(0x00, 0xC8, 0x00);
    else if (pct > 20) color = lv_color_make(0xFF, 0xA5, 0x00);
    else               color = lv_color_make(0xFF, 0x00, 0x00);
    lv_obj_set_style_arc_color(arc_battery, color, LV_PART_INDICATOR);
}

static void update_temperature(void)
{
    if (!temp_handle) return;
    float tsens = 0.0f;
    temperature_sensor_get_celsius(temp_handle, &tsens);
    char buf[24];
    snprintf(buf, sizeof(buf), "%.1f C", tsens);
    lv_label_set_text(lbl_temp, buf);

    /* Indicador de estado según temperatura */
    if (tsens < 50.0f) {
        lv_label_set_text(lbl_status, "Estado: OK");
        lv_obj_set_style_text_color(lbl_status, lv_color_make(0x00, 0xC8, 0x00), 0);
    } else if (tsens < 70.0f) {
        lv_label_set_text(lbl_status, "Estado: ALERTA");
        lv_obj_set_style_text_color(lbl_status, lv_color_make(0xFF, 0xA5, 0x00), 0);
    } else {
        lv_label_set_text(lbl_status, "Estado: CRITICO");
        lv_obj_set_style_text_color(lbl_status, lv_color_make(0xFF, 0x00, 0x00), 0);
    }
}

static void update_uptime(void)
{
    uint32_t secs = (uint32_t)(esp_timer_get_time() / 1000000ULL);
    char buf[16];
    snprintf(buf, sizeof(buf), "%02lu:%02lu:%02lu",
             secs / 3600, (secs % 3600) / 60, secs % 60);
    lv_label_set_text(lbl_uptime, buf);
}

static void on_update_timer(lv_timer_t *t)
{
    (void)t;
    update_battery();
    update_temperature();
    update_uptime();
}

/* Swipe para navegar entre pantallas */
static void on_swipe(lv_event_t *e)
{
    lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
    if (dir == LV_DIR_LEFT)  ui_screens_navigate(SCREEN_SYSTEM);
    if (dir == LV_DIR_RIGHT) ui_screens_navigate(SCREEN_SETTINGS);
}

void scr_home_force_refresh(void)
{
    update_battery();
    update_temperature();
    update_uptime();
}

void scr_home_prepare(void)
{
    /* Arco batería */
    arc_battery = lv_arc_create(ui_scrHome);
    lv_arc_set_range(arc_battery, 0, 100);
    lv_arc_set_value(arc_battery, 0);
    lv_arc_set_bg_angles(arc_battery, 135, 45);
    lv_obj_set_size(arc_battery, 90, 90);
    lv_obj_align(arc_battery, LV_ALIGN_TOP_MID, 0, 10);
    lv_obj_remove_style(arc_battery, NULL, LV_PART_KNOB);

    lbl_battery = lv_label_create(ui_scrHome);
    lv_label_set_text(lbl_battery, "-%");
    lv_obj_align_to(lbl_battery, arc_battery, LV_ALIGN_CENTER, 0, 0);

    /* Temperatura */
    lv_obj_t *t1 = lv_label_create(ui_scrHome);
    lv_label_set_text(t1, "Temp. chip");
    lv_obj_align(t1, LV_ALIGN_TOP_MID, 0, 115);

    lbl_temp = lv_label_create(ui_scrHome);
    lv_label_set_text(lbl_temp, "-- C");
    lv_obj_set_style_text_font(lbl_temp, &lv_font_montserrat_16, 0);
    lv_obj_align(lbl_temp, LV_ALIGN_TOP_MID, 0, 138);

    /* Indicador de estado */
    lbl_status = lv_label_create(ui_scrHome);
    lv_label_set_text(lbl_status, "Estado: OK");
    lv_obj_align(lbl_status, LV_ALIGN_TOP_MID, 0, 170);

    /* Uptime */
    lv_obj_t *t2 = lv_label_create(ui_scrHome);
    lv_label_set_text(t2, "Uptime");
    lv_obj_align(t2, LV_ALIGN_TOP_MID, 0, 210);

    lbl_uptime = lv_label_create(ui_scrHome);
    lv_label_set_text(lbl_uptime, "00:00:00");
    lv_obj_set_style_text_font(lbl_uptime, &lv_font_montserrat_16, 0);
    lv_obj_align(lbl_uptime, LV_ALIGN_TOP_MID, 0, 233);

    /* Swipe */
    lv_obj_add_event_cb(ui_scrHome, on_swipe, LV_EVENT_GESTURE, NULL);

    /* Periféricos */
    temperature_sensor_config_t ts_cfg =
        TEMPERATURE_SENSOR_CONFIG_DEFAULT(-10, 80);
    temperature_sensor_install(&ts_cfg, &temp_handle);
    temperature_sensor_enable(temp_handle);
    bsp_battery_init();
}

void scr_home_init(void)
{
    update_battery();
    update_temperature();
    update_uptime();
    tmr_update = lv_timer_create(on_update_timer, 1000, NULL);
    ESP_LOGD(TAG, "init");
}

void scr_home_uninit(void)
{
    if (tmr_update) { lv_timer_del(tmr_update); tmr_update = NULL; }
    ESP_LOGD(TAG, "uninit");
}

void scr_home_step(void) { }
