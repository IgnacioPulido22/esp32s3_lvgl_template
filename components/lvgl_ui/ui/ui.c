#include "ui.h"

lv_obj_t *ui_scrHome     = NULL;
lv_obj_t *ui_scrSystem   = NULL;
lv_obj_t *ui_scrSettings = NULL;

void ui_init(void) {
    ui_scrHome     = lv_obj_create(NULL);
    ui_scrSystem   = lv_obj_create(NULL);
    ui_scrSettings = lv_obj_create(NULL);
}
