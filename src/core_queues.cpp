#include "core_queues.h"

void systemDebug(std::string text,QueueHandle_t debug_queue) {
    queuePacket* packet = new queuePacket();
    std::string* temp = new std::string(text);
    packet->operation = Print_System_Debug;
    packet->data = temp;
    if (xQueueSend(debug_queue,&packet,0) != pdTRUE) {
        delete temp;
        delete packet;
        return;
    }
}

void systemNotification(std::string text,QueueHandle_t display_queue) {
    queuePacket* packet = new queuePacket();
    string* temp = new string(text.c_str());
    packet->operation = Display_Error;
    packet->data = temp;
    if (xQueueSend(display_queue,&packet,0) != pdTRUE) {
        delete temp;
        delete packet;
        return;
    }
}