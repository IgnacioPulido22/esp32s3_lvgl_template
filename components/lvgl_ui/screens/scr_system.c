#include "scr_system.h"
#include "scr_home.h"
#include "scr_settings.h"
#include "screens.h"
#include "ui.h"
#include "esp_log.h"
#include "esp_heap_caps.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_idf_version.h"
#include "freertos/FreeRTOS.h"

static const char *TAG = "scr_system";

static lv_obj_t   *lbl_heap     = NULL;
static lv_obj_t   *lbl_heap_min = NULL;
static lv_obj_t   *lbl_chip     = NULL;
static lv_timer_t *tmr_update   = NULL;
static uint32_t    heap_min     = UINT32_MAX;

static void update_system(void)
{
    uint32_t heap_free = esp_get_free_heap_size();
    if (heap_free < heap_min) heap_min = heap_free;

    char buf[48];
    snprintf(buf, sizeof(buf), "Heap libre: %lu B", heap_free);
    lv_label_set_text(lbl_heap, buf);

    snprintf(buf, sizeof(buf), "Heap min: %lu B", heap_min);
    lv_label_set_text(lbl_heap_min, buf);
}

static void on_swipe(lv_event_t *e)
{
    (void)e;
    lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
    if (dir == LV_DIR_LEFT)  ui_screens_navigate(SCREEN_SETTINGS);
    if (dir == LV_DIR_RIGHT) ui_screens_navigate(SCREEN_HOME);
}

static void on_update_timer(lv_timer_t *t)
{
    (void)t;
    update_system();
}

void scr_system_reset_heap_min(void)
{
    heap_min = esp_get_free_heap_size();
    update_system();
}

void scr_system_prepare(void)
{
    /* Título */
    lv_obj_t *title = lv_label_create(ui_scrSystem);
    lv_label_set_text(title, "Sistema");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_16, 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);

    /* Info estática del chip */
    esp_chip_info_t chip;
    esp_chip_info(&chip);
    uint32_t flash_size = 0;
    esp_flash_get_size(NULL, &flash_size);

    char buf[64];
    snprintf(buf, sizeof(buf), "Cores: %d | %d MHz", chip.cores, 240);
    lv_obj_t *lbl_cores = lv_label_create(ui_scrSystem);
    lv_label_set_text(lbl_cores, buf);
    lv_obj_align(lbl_cores, LV_ALIGN_TOP_MID, 0, 45);

    snprintf(buf, sizeof(buf), "IDF: %s", IDF_VER);
    lv_obj_t *lbl_idf = lv_label_create(ui_scrSystem);
    lv_label_set_text(lbl_idf, buf);
    lv_obj_align(lbl_idf, LV_ALIGN_TOP_MID, 0, 75);

    snprintf(buf, sizeof(buf), "Flash: %lu MB", flash_size / (1024 * 1024));
    lbl_chip = lv_label_create(ui_scrSystem);
    lv_label_set_text(lbl_chip, buf);
    lv_obj_align(lbl_chip, LV_ALIGN_TOP_MID, 0, 105);

    /* Info dinámica */
    lbl_heap = lv_label_create(ui_scrSystem);
    lv_label_set_text(lbl_heap, "Heap libre: -- B");
    lv_obj_align(lbl_heap, LV_ALIGN_TOP_MID, 0, 145);

    lbl_heap_min = lv_label_create(ui_scrSystem);
    lv_label_set_text(lbl_heap_min, "Heap min: -- B");
    lv_obj_align(lbl_heap_min, LV_ALIGN_TOP_MID, 0, 175);

    lv_obj_t *hint = lv_label_create(ui_scrSystem);
    lv_label_set_text(hint, "[boton = reset min]");
    lv_obj_align(hint, LV_ALIGN_TOP_MID, 0, 215);

    /* Swipe */
    lv_obj_add_event_cb(ui_scrSystem, on_swipe, LV_EVENT_GESTURE, NULL);
}

void scr_system_init(void)
{
    update_system();
    tmr_update = lv_timer_create(on_update_timer, 1000, NULL);
    ESP_LOGD(TAG, "init");
}

void scr_system_uninit(void)
{
    if (tmr_update) { lv_timer_del(tmr_update); tmr_update = NULL; }
    ESP_LOGD(TAG, "uninit");
}

void scr_system_step(void) { }
