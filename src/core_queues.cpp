#include "core_queues.h"

void systemDebug(std::string text,QueueHandle_t debug_queue) {
    queuePacket* packet = new queuePacket();
    std::string* temp = new std::string(text);
    packet->operation = Print_System_Debug;
    packet->data = temp;
    xQueueSend(debug_queue,&packet,0);
}

void systemNotification(std::string text,QueueHandle_t display_queue) {
    queuePacket* packet = new queuePacket();
    std::string* temp = new std::string(text);
    packet->operation = Display_Error;
    packet->data = temp;
    xQueueSend(display_queue,&packet,0);
}