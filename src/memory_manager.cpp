#include "memory_manager.h"

Memory_Manager::Memory_Manager(Core* system_core):_system_core(system_core){}

void Memory_Manager::begin() {
    systemDebug("Memory Manager Initialized",_system_core->queues.debug_manager);
    while (true) {
        queuePacket* packet = nullptr;
        if (xQueueReceive(_system_core->queues.memory_manager,&packet,portMAX_DELAY) == pdTRUE) {
            switch (packet->operation) {

                case OS_MALLOC: {
                    void* usable_memory = mem_alloc(*static_cast<size_t*>(packet->data));
                    queuePacket* new_packet = new queuePacket;
                    packet->data = usable_memory;
                    packet->operation = OS_MALLOC_OUTGOING;
                    xQueueSend(packet->sender,new_packet,portMAX_DELAY);
                    delete packet->data;
                    break;
                }

                case OS_FREE: {
                    mem_free(packet->data);
                    break;
                }

                case OS_FREE_ALL: {
                    mem_free_all();
                    break;
                }

            }
            delete packet;
        }
    }
}

void* Memory_Manager::mem_alloc(size_t size) {
    void* temp = malloc(size);
    if (temp != nullptr) {
        try {
            allocated_memory.push_back(temp);
        } catch(const std::bad_alloc) {
            //Some kind of safe crash or program exit
        }
        return temp;
    } 
    systemDebug("Failed to allocate memory: " + std::to_string(ESP.getFreeHeap()) + " / " + std::to_string(ESP.getHeapSize()) + " used",_system_core->queues.debug_manager);
    return temp;
}

void Memory_Manager::mem_free(void* pointer) {
    int pointer_loc;
    bool pointer_found = false;

    for (int vec_num = 0; vec_num < allocated_memory.size(); vec_num++) {
        if (allocated_memory[vec_num] == pointer) {
            pointer_loc = vec_num;
            pointer_found = true;
        }
    }

    if (pointer_found) {
        allocated_memory.erase(allocated_memory.begin()+pointer_loc);
    } else {
        systemDebug("Memory release request not found in directory",_system_core->queues.debug_manager);
    }
    if (pointer != nullptr) {
        free(pointer);
    }
}

void Memory_Manager::mem_free_all() {
    for (int vec_num = 0; vec_num < allocated_memory.size(); vec_num++) {
        if (allocated_memory[vec_num] != nullptr) {
            free(allocated_memory[vec_num]);
        }
    }
    allocated_memory.clear();
}