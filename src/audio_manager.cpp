#include "audio_manager.h"

#define BUZZER 48

Audio_Manager::Audio_Manager(Core* system_core):_system_core(system_core) {

};

void Audio_Manager::playTone(unsigned int frequency,int time_ms) {
    tone(BUZZER,frequency);
    vTaskDelay(pdMS_TO_TICKS(time_ms));
    noTone(BUZZER);
};

void Audio_Manager::begin() {
    systemDebug("Audio Manager Initialized",_system_core->queues.debug_manager);
    #if DEBUG == 0 
        playTone(500,300);
        playTone(750,300);
        playTone(1000,300);
    #endif 
    while (true) {
        queuePacket* packet = nullptr;
        if (xQueueReceive(_system_core->queues.audio_manager,&packet,portMAX_DELAY) == pdTRUE) {
            switch (packet->operation) {
                case (PLAY_SOUND): {
                    SoundByte* sound = static_cast<SoundByte*>(packet->data);
                    playTone(sound->frequency,sound->time_ms);
                    delete sound;
                    break;
                }
            }
            delete packet;
        }
    }
}