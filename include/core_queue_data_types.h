#pragma once

#include <Arduino.h>
#include <string>

struct SSIDS {
    std::string* ssids[10];
    int amount;
};

struct packet {
    std::string Ip_address = "";
    int port;
    std::string data = "";
};

struct downloadRequest {
    std::string link;
    std::string download_location;
};

struct draw_string {
    std::string text;
    int color;
    int x;
    int y;
};

struct draw_pixel {
    int x;
    int y;
};

struct draw_line {
    int x0;
    int y0;
    int x1;
    int y1;
};

struct queueFile {
    std::string file_name;
    uint8_t* data;
};