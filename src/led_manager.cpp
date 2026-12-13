#include "led_manager.h"
#include <Adafruit_NeoPixel.h>

Adafruit_NeoPixel led_strip(LED_COUNT,LED_PIN,NEO_GRB + NEO_KHZ800);

Led_Manager::Led_Manager(Core* system_core):_system_core(system_core) {};

void Led_Manager::begin() {
    if (!led_strip.begin()) {
        systemDebug("Failed to initialize LED Controller",_system_core->queues.debug_manager);
        while (true) {
            queuePacket* packet = nullptr;
            xQueueReceive(_system_core->queues.led_manager,&packet,portMAX_DELAY);
            delete packet;
        }
        
    } else {
        systemDebug("LEDs Initialized",_system_core->queues.debug_manager);
        led_strip.setBrightness(20);
        while (true) {
            queuePacket* packet = nullptr;
            xQueueReceive(_system_core->queues.led_manager,&packet,portMAX_DELAY);
            switch (packet->operation) {
                case 0:
                    break;
                case 1:
                    clearLeds();
                    break;
            }
        }
    }
};

void Led_Manager::setLeds(uint8_t colors[LED_COUNT][3]) {
    for (int i = 0; i <= LED_COUNT; i++) {
        led_strip.setPixelColor(i,led_strip.Color(colors[i][0],colors[i][1],colors[i][2]));
    }
    led_strip.show();
};

void Led_Manager::clearLeds() {
    led_strip.clear();
    led_strip.show();
}