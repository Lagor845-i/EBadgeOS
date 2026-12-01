#pragma once

#include <Arduino.h>
#include <string.h>

#include "display_config.h"
#include "core.h"
#include "queue"

class Display_Manager {
public:
    
    Display_Manager(Core* system_core);

    void begin();

private:
    void swap_display_buffer();
    void printToLog(std::string text);
    void drawString(std::string text,int color,int x,int y);

    void drawNotificationText();
    void forceLovyanGFXSymbols();

    //Display info
    int getDisplayWidth();
    int getDisplayHeight();

    //Display operations

    void fill(uint16_t color);
    void setDisplayBuffer(LGFX_Sprite* sprite);
    void updateDisplay();
    void sendNotification(std::string notification);
    bool displayingNotification();
    void displayNotification();
    void error(std::string error);
    bool setBackground(LGFX_Sprite sprite);

    //Window width and height
    uint16_t _width;
    uint16_t _height;

    //Allows this to call functions from around the system if needed
    Core* _system_core;

    //Double buffer setup
    bool _current_buffer = true;
    int _notification_first = false;
    LGFX_Sprite* _display_buffer;
    LGFX_Sprite _buffer1 = LGFX_Sprite();
    LGFX_Sprite _buffer2 = LGFX_Sprite();

    //Notification display data
    std::queue<std::string> _notification_queue;
    std::string _notification_text;
    
    LGFX_Sprite _notification_sprite;
    time_t _notification_timer_start = 0;
    bool _notification_active;
    int _notification_time_limit;
};
