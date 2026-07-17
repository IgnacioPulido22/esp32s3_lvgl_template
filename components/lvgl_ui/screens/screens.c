#include "screens.h"
#include "scr_home.h"
#include "scr_system.h"
#include "scr_settings.h"
#include "ui.h"
#include "esp_log.h"

static const char *TAG = "screens";

static const screen_config_t screen_configs[SCREEN_MAX] = {
    [SCREEN_HOME]     = SCREEN_REGISTER("Home",     ui_scrHome,     home),
    [SCREEN_SYSTEM]   = SCREEN_REGISTER("System",   ui_scrSystem,   system),
    [SCREEN_SETTINGS] = SCREEN_REGISTER("Settings", ui_scrSettings, settings),
};

static ui_screens_t current_screen = SCREEN_HOME;
static ui_screens_t next_screen    = SCREEN_HOME;

ui_screens_t ui_screens_get_current(void)
{
    return current_screen;
}

void ui_screens_prepare(void)
{
    for (int i = 0; i < SCREEN_MAX; i++) {
        if (screen_configs[i].prepare) {
            screen_configs[i].prepare();
        }
    }
    lv_scr_load(*screen_configs[SCREEN_HOME].screen);
    if (screen_configs[SCREEN_HOME].init) {
        screen_configs[SCREEN_HOME].init();
    }
}

void ui_screens_navigate(ui_screens_t target)
{
    if (target >= SCREEN_MAX) return;
    next_screen = target;
}

void ui_screens_step(void)
{
    if (next_screen != current_screen) {
        if (screen_configs[current_screen].uninit) {
            screen_configs[current_screen].uninit();
        }
        current_screen = next_screen;
        lv_scr_load_anim(*screen_configs[current_screen].screen,
                         LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, false);
        if (screen_configs[current_screen].init) {
            screen_configs[current_screen].init();
        }
        ESP_LOGI(TAG, "navigated to: %s",
                 screen_configs[current_screen].name);
    }

    if (screen_configs[current_screen].step) {
        screen_configs[current_screen].step();
    }
}
