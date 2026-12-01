#pragma once

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

#include <ArduinoJson.h>

#include "core.h"

struct Wifi_Download {
  std::string url;
  std::string file_name;
  std::string save_location;
  QueueHandle_t file_manager_queue;
};

void wifiDownloadBackgroundProcess(void* download_info);

class Wifi_Manager {
  public:
    Wifi_Manager(Core* system_core);
    void begin();
    
  private:
    bool connectToKnownNetwork(std::string SSID);
    bool connectToNewNetwork(std::string ssid,std::string password);
    bool getWifiInfo();

    bool startDownload(std::string url,std::string save_location);
    bool doingCurrentDownload();

    bool _downloading = false;
    Core* _system_core;
};