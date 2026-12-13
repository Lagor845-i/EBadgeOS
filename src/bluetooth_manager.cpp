#include "bluetooth_manager.h"

Bluetooth_Manager::Bluetooth_Manager(Core* system_core):_system_core(system_core) {
  
};

void Bluetooth_Manager::begin() {
    systemDebug("Bluetooth Initialized",_system_core->queues.debug_manager);
    while (true) {
        queuePacket* packet = nullptr;
        if (xQueueReceive(_system_core->queues.bluetooth_manager,&packet,portMAX_DELAY) == pdTRUE) {
            delete packet;
        }
    }
}