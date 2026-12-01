#include "audio_manager.h"

#define BUZZER 48

Audio_Manager::Audio_Manager(Core* system_core):_system_core(system_core) {
    tone(BUZZER,500);
    vTaskDelay(300);
    tone(BUZZER,750);
    vTaskDelay(300);
    tone(BUZZER,1000);
    vTaskDelay(300);
    noTone(BUZZER);
};

void Audio_Manager::playTone(uint8_t frequency) {
    tone(BUZZER,frequency);
};

void Audio_Manager::begin() {
    while (true) {
        queuePacket* packet = nullptr;
        if (xQueueReceive(_system_core->queues.audio_manager,&packet,portMAX_DELAY) == pdTRUE) {
            delete packet;
        }
    }
}