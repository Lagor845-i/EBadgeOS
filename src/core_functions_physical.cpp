#include "core_functions_physical.h"

void sleep(int ms) {
    vTaskDelay(pdMS_TO_TICKS(ms));
}

void merge_function_to_core(Core* core) {
    core->functions.sleep = sleep;
}