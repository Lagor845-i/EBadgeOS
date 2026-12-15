#include "display_manager.h"

Display_Manager::Display_Manager(Core* system_core):_system_core(system_core) {
    _width = SCREEN_WIDTH;
    _height = SCREEN_HEIGHT;
};

void Display_Manager::begin() {
    lcd.init();
    lcd.initDMA();
    lcd.setRotation(SCREEN_ROTATION);
    lcd.setColorDepth(SCREEN_COLOR_DEPTH);
    lcd.clear();
    systemDebug("Display Initialized",_system_core->queues.debug_manager);
    _notification_text = "";
    _notification_time_limit = 0;

    _buffer1.setPsram(true);
    _buffer1.setColorDepth(SCREEN_COLOR_DEPTH);
    _buffer1.createSprite(_width,_height);
    _buffer2.setPsram(true);
    _buffer2.setColorDepth(SCREEN_COLOR_DEPTH);
    _buffer2.createSprite(_width,_height);

    _display_buffer = &_buffer1;

    while (true) {
        queuePacket* packet = nullptr;
        if (xQueueReceive(_system_core->queues.display_manager,&packet,portMAX_DELAY) == pdTRUE) {
            switch (packet->operation) {
                case Reset_Display: {
                    _buffer1.fillScreen(TFT_BLACK);
                    _buffer2.fillScreen(TFT_BLACK);
                    break;
                }

                case Update_Display: {
                    updateDisplay();
                    break;
                }

                case Fill_Screen: {
                    uint16_t* color = static_cast<uint16_t*>(packet->data);
                    fill(*color);
                    delete color;
                    break;
                }

                case Draw_String: {
                    draw_string* data_string = static_cast<draw_string*>(packet->data);
                    drawString(data_string->text.c_str(),data_string->color,data_string->x,data_string->y);
                    delete data_string;
                    break;
                }

                case Draw_Rectangle: {
                    draw_rectangle* rectangle_data = static_cast<draw_rectangle*>(packet->data);
                    _display_buffer->setColor(rectangle_data->color);
                    _display_buffer->drawRect(rectangle_data->x0,rectangle_data->y0,rectangle_data->x1,rectangle_data->y1);
                    delete rectangle_data;
                    break;
                }

                case Draw_Circle: {
                    draw_circle* circle_data = static_cast<draw_circle*>(packet->data);
                    _display_buffer->setColor(circle_data->color);
                    _display_buffer->drawCircle(circle_data->x,circle_data->y,circle_data->r,circle_data->color);
                    delete circle_data;
                    break;
                }

                case Draw_Line: {
                    draw_line* line_data = static_cast<draw_line*>(packet->data);
                    _display_buffer->setColor(line_data->color);
                    _display_buffer->drawLine(line_data->x0,line_data->y0,line_data->x1,line_data->y1);
                    delete line_data;
                    break;
                }

                case Draw_Pixel: {
                    draw_pixel* pixel_data = static_cast<draw_pixel*>(packet->data);
                    _display_buffer->setColor(pixel_data->color);
                    _display_buffer->drawPixel(pixel_data->x,pixel_data->y);
                    delete pixel_data;
                    break;
                }

                case Display_Notification: {
                    string* text = (string*)packet->data;
                    _notification_queue.push(text->c_str());
                    delete text;
                    break;
                }

                case Display_Error: {
                    string* text = (string*)packet->data;
                    error(text->c_str());
                    delete text;
                    break;
                }
            }
            delete packet;
        }
    }
};

void Display_Manager::updateDisplay() {
    drawNotificationText();
    lcd.waitDMA();
    _display_buffer->pushSprite(&lcd,0,0);
    //lcd.pushImageDMA(0,0,_display_buffer->width(),_display_buffer->height(),_display_buffer->getBuffer());
    systemDebug("Updated Display",_system_core->queues.debug_manager);
    swap_display_buffer();
}

void Display_Manager::swap_display_buffer() {
    if (_current_buffer) {
        _display_buffer = &_buffer2;
        _display_buffer->fillScreen(TFT_BLACK);
        _current_buffer = false;
    } else {
        _display_buffer = &_buffer1;
        _display_buffer->fillScreen(TFT_BLACK);
        _current_buffer = true;
    }
}

void Display_Manager::fill(uint16_t color) {
    _display_buffer->fillScreen(color);
};

int Display_Manager::getDisplayWidth() {
    return _width;
}

int Display_Manager::getDisplayHeight() {
    return _height;
}

void Display_Manager::error(std::string error) {
    _display_buffer->fillScreen(TFT_BLUE);
    drawString(error,TFT_WHITE,10,int(_height/3));
    updateDisplay();
}

void Display_Manager::drawNotificationText() {
    _notification_sprite.deleteSprite();
    if (!_notification_queue.empty() or _notification_active) {
        if (!_notification_active == false) {
            _notification_text = _notification_queue.front();
            _notification_queue.pop();
            _notification_timer_start = millis();
            _notification_first = true;
        }
        int notification_width = NOTIFICATION_PIXELS_PER_CHARACTER * _notification_text.length();
        if (_notification_first) {
            _notification_sprite.setPsram(true);
            _notification_sprite.setColorDepth(SCREEN_COLOR_DEPTH);
            _notification_sprite.createSprite(notification_width,NOTIFICATION_HEIGHT);
            _notification_sprite.setTextColor(TFT_WHITE);
            _notification_sprite.setTextSize(NOTIFICATION_TEXT_SIZE);
            _notification_sprite.setCursor(SCREEN_WIDTH - notification_width - NOTIFICATION_X_OFFSET,SCREEN_HEIGHT - NOTIFICATION_HEIGHT - NOTIFICATION_Y_HEIGHT);
            _notification_sprite.print(_notification_text.c_str());
            _notification_first = false;
        }
        _display_buffer->pushImageDMA(_width,_height,notification_width,NOTIFICATION_HEIGHT,_notification_sprite.getBuffer());
    }
    if (millis() - _notification_timer_start >= _notification_time_limit * 1000) {
        _notification_active = false;
    } else {
        _notification_active = true;
    }
}

void Display_Manager::drawString(std::string text,int color,int x,int y) {
    _display_buffer->setTextColor(color);
    _display_buffer->setTextSize(4);
    _display_buffer->setCursor(x, y);
    _display_buffer->print(text.c_str());
};