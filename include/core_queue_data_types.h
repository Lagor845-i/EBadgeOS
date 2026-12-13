#pragma once

#include <Arduino.h>
#include "os_string.h"

//Wifi

struct SSIDS {
    string* ssids[10];
    int amount;
};

struct packet {
    string Ip_address = "";
    int port;
    string data = "";
};

struct downloadRequest {
    string link;
    string download_location;
};


//Audio

struct SoundByte {
    unsigned int frequency;
    int time_ms;
};

//File System

struct queueFile {
    string file_name;
    uint8_t* data;
    size_t size;
};

//Display

struct draw_string {
    string text;
    uint16_t color;
    int x;
    int y;
};


struct draw_pixel {
    int x;
    int y;
    uint16_t color;
};

struct draw_line {
    int x0;
    int y0;
    int x1;
    int y1;
    uint16_t color;
};

struct draw_circle {
    int x;
    int y;
    int r;
    uint16_t color;
};

struct draw_rectangle {
    int x0;
    int y0;
    int x1;
    int y1;
    uint16_t color;
};