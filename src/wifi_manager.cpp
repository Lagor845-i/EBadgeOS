#include "wifi_manager.h"

void wifiDownloadBackgroundProcess(void* download_info) {
  HTTPClient http;
  WiFiClientSecure secure_client;
  Wifi_Download* download = static_cast<Wifi_Download*>(download_info);
  
  const char* headerKeys[] = {"Content-Disposition"};
  const size_t headerKeyCount = 1;
    
  http.collectHeaders(headerKeys, headerKeyCount);
  http.begin(secure_client,download->url.c_str());

  http.GET();

  if (download->file_name == "") {
    
  }

  queuePacket* queue_packet = new queuePacket;
  queueFile* queue_file = new queueFile;
  queue_file->data;
  queue_file->file_name = string(std::string(download->save_location + "/" + download->file_name).c_str());
  queue_packet->operation = APPEND_TO_FILE;
  queue_packet->data = queue_file;
  xQueueSend(download->file_manager_queue,queue_packet,portMAX_DELAY);
  
  delete download;
  vTaskDelete(NULL);
}

Wifi_Manager::Wifi_Manager(Core* system_core):_system_core(system_core) {
    
};

void Wifi_Manager::begin() {
    systemDebug("Wifi Initialized",_system_core->queues.debug_manager);
    while (true) {
        queuePacket* packet = nullptr; 
        xQueueReceive(_system_core->queues.wifi_manager,&packet,portMAX_DELAY);
        switch (packet->operation) {
            case Connect_To_Known_Network: {
                if (packet->data) {
                    string* SSID = static_cast<string*>(packet->data);
                    connectToKnownNetwork(SSID->c_str());
                    delete SSID;
                } else {
                    connectToKnownNetwork("");
                }
                break;
            }

            case Connect_To_New_Network:
                delete packet->data;
            break;

            case Add_Download_In_Background:
                downloadRequest* download = static_cast<downloadRequest*>(packet->data);
                startDownload(download->link.c_str(),download->download_location.c_str());
                delete download;
            break;
        }
        delete packet;
    }   
}

bool Wifi_Manager::connectToKnownNetwork(std::string SSID = "") {
    if (WiFi.getMode() != WIFI_STA) {
        WiFi.mode(WIFI_STA);
    }
    if (WiFi.isConnected()) {
        WiFi.disconnect();
    }
    if (SSID == "") {
        
    }
    WiFi.begin();
    return true;
}

bool Wifi_Manager::connectToNewNetwork(std::string SSID,std::string password) {
    if (WiFi.getMode() != WIFI_STA) {
        WiFi.mode(WIFI_STA);
    }
    if (WiFi.isConnected()) {
        WiFi.disconnect();
    }
    if (SSID == "") {
        return false;
    }
    WiFi.begin();
    return true;
}

bool Wifi_Manager::startDownload(std::string url,std::string save_location) {
    Wifi_Download* wifi_download = new Wifi_Download;
    wifi_download->url = url;
    wifi_download->save_location = save_location;
    wifi_download->file_manager_queue = _system_core->queues.file_system_manager;
    xTaskCreate(wifiDownloadBackgroundProcess,"Background Download Process",2048,wifi_download,2,nullptr);
    return true;
}

bool Wifi_Manager::doingCurrentDownload() {
    return _downloading;
}