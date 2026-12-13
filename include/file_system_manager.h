#include "config.h"
#include "core.h"

#include <SD.h>
#include <SPI.h>
#include <string>
#include <Arduino.h>
#include <LittleFS.h>

#define MAX_ELF_FILES 32
#define FILENAME_SIZE 12

class File_System_Manager {
  public:
    File_System_Manager(Core* system_core);
    void begin();

  private:
    queueFile* readFile(std::string loc);
    void writeToFile(std::string loc,uint8_t* bytes,size_t size);
    void getAppFiles(char apps[MAX_ELF_FILES][FILENAME_MAX]);
    bool fileExistsByName(std::string file_loc);
    bool fileExistsByFile(File file);
    int getCardSize();
    void appendToFile(std::string loc,uint8_t* bytes,size_t size);
    std::string* readFileSystem(bool int_ext);

    bool sd_card_installed = false;
    Core* _system_core;
};