#include "settings.h"

uint32_t sensors_storage_period_ms = 60000;
uint32_t sensors_ui_period_ms      = 60000;

bool bme280_not_accessible  = true;
bool ds18b20_not_accessible = true;

void basic_settings(void){
    // there will be initial configuration of the system before running
    return;
}
