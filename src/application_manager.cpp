#include "application_manager.h"

extern "C" {
  void* os_api = nullptr;
}


Application_Manager::Application_Manager(Core* system_core):_system_core(system_core) {
  systemDebug("Starting Application Manager",_system_core->queues.debug_manager);
  merge_function_to_core(_system_core);
  register_custom_elf_symbols();
}


void Application_Manager::Begin() {
  requestELFFile(BOOT_APP);
  systemDebug("Requested ELF file at: " + BOOT_APP,_system_core->queues.debug_manager);
  os_api = _system_core;
  while (true) {
    queuePacket* packet = nullptr;
    if (xQueueReceive(_system_core->queues.application_manager,&packet,portMAX_DELAY) == pdTRUE) {
      
      switch (packet->operation) {
        case RECEIVE_FILE_OUTGOING: {
          queueFile* temp = static_cast<queueFile*>(packet->data);
          bootFile(temp->data);
          delete temp->data;
          delete temp;
          break;
        }

        case BOOT_APP_FILE: {
          string* temp = static_cast<string*>(packet->data);
          requestELFFile(temp->c_str());
          delete temp;
          break;
        }
      }
      
      delete packet;
    }
  }
}

bool Application_Manager::requestELFFile(std::string file_name) {
  queuePacket* packet = new queuePacket();
  packet->sender = _system_core->queues.application_manager;
  packet->operation = READ_FILE;
  string* temp = new string(file_name.c_str());
  packet->data = temp;
  if (xQueueSend(_system_core->queues.file_system_manager,&packet,1) == pdTRUE) {
    return true;
  }
  delete temp;
  delete packet;
  return false;
}

//Used chatgpt on this function for assistance with the ELF loading.
bool Application_Manager::bootFile(uint8_t* file_bytes) {
  if (file_bytes == nullptr) {
    systemDebug("File bytes recieved are empty.",_system_core->queues.debug_manager);
    return false;
  }

  if (esp_elf_init(&current_app) != ESP_OK) {
    systemDebug("Failed to init elf file",_system_core->queues.debug_manager);
    return false;
  }

  if (esp_elf_relocate(&current_app,file_bytes) != ESP_OK) {
    systemDebug("Invalid Elf Configuration",_system_core->queues.debug_manager);
    esp_elf_deinit(&current_app);
    return false;
  }

  systemDebug("App passed all checks",_system_core->queues.debug_manager);
  //Sets the entry for the ELF application. Had to convert it in order for it to be able to plug into a void* function pointer
  if (esp_elf_request(&current_app,0,0,nullptr) != ESP_OK) {
    systemDebug("Failed to Boot ELF",_system_core->queues.debug_manager);
    systemNotification("File Failed",_system_core->queues.display_manager);
    return false;
  }
  systemDebug("App closing",_system_core->queues.debug_manager);

  esp_elf_deinit(&current_app);

  return true;
}