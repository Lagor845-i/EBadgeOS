#include "file_system_manager.h"

#define SD_CS 40
#define SD_MOSI 39
#define SD_CLK 38
#define SD_MISO 37

SPIClass sdSPI(FSPI);

File_System_Manager::File_System_Manager(Core* system_core):_system_core(system_core) {
    if (!LittleFS.begin()) {
        systemDebug("Local File System Unavailable or Missing",_system_core->queues.debug_manager);
    } else {
        systemDebug("Local File System found with " + std::to_string(LittleFS.totalBytes() - LittleFS.usedBytes()) + " / " + std::to_string(LittleFS.totalBytes()) + " bytes available",_system_core->queues.debug_manager);
    }
    sdSPI.begin(
        SD_CLK,
        SD_MISO,
        SD_MOSI,
        SD_CS
    );
    vTaskDelay(pdMS_TO_TICKS(1));
    if (!SD.begin(SD_CS,sdSPI,10000000,"/sd",30,true)) {
        systemDebug("No SD card installed...",_system_core->queues.debug_manager);
    } else {
        systemDebug("SD card detected with " + std::to_string(getCardSize()) + " Bytes",_system_core->queues.debug_manager);
        sd_card_installed = true;
        if (!SD.open("/apps")) {
            SD.mkdir("/apps");
        }
    }
};

void File_System_Manager::begin() {
    readFileSystem(1);
    while (true) {
        queuePacket* packet = nullptr;
        xQueueReceive(_system_core->queues.file_system_manager,&packet,portMAX_DELAY);
        systemDebug("Recieved file request",_system_core->queues.debug_manager);
        switch (packet->operation) {
            case READ_FILE: {
                queuePacket* new_packet = new queuePacket();
                new_packet->operation = RECEIVE_FILE_OUTGOING;
                string* temp = static_cast<string*>(packet->data);
                queueFile* file;
                file = readFile(temp->c_str());
                file->file_name = *temp;
                new_packet->data = file;
                xQueueSend(packet->sender,&new_packet,portMAX_DELAY);
                delete temp;
                delete packet;
                break; 
            }
            case WRITE_TO_FILE: {
                queueFile* file = static_cast<queueFile*>(packet->data);
                writeToFile(file->file_name.c_str(),file->data,file->size);
                delete file;
                delete packet; 
                break; 
            }
            case APPEND_TO_FILE:
                queueFile* file = static_cast<queueFile*>(packet->data);
                appendToFile(file->file_name.c_str(),file->data,file->size);
                delete file;
                delete packet; 
                break; 
        }
    }
}

int File_System_Manager::getCardSize() {
    return SD.cardSize();
}

void File_System_Manager::appendToFile(std::string loc,uint8_t* bytes,size_t size) {

    std::string data = loc.substr(0, loc.find("/"));
    File file_handle;

    if (data == INTERNAL_STORAGE) {
        std::string file = loc.substr(std::string("local:/").length());
        file_handle = LittleFS.open(file.c_str(),FILE_APPEND);
        

    } else if (data == EXTERNAL_STORAGE) {
        std::string file = loc.substr(std::string("SD:").length());
        file_handle = SD.open(file.c_str(),FILE_APPEND);
    }

    file_handle.write(bytes,size);
    file_handle.close();
    delete[] bytes;
}

void File_System_Manager::writeToFile(std::string loc,uint8_t* bytes,size_t size) {

    std::string data = loc.substr(0, loc.find('/'));
    File file_handle;

    if (data == INTERNAL_STORAGE) {
        std::string file = loc.substr(std::string("local:").length());
        file_handle = LittleFS.open(file.c_str(),FILE_WRITE);
        

    } else if (data == EXTERNAL_STORAGE) {
        std::string file = loc.substr(std::string("SD:").length());
        file_handle = SD.open(file.c_str(),FILE_WRITE);
    }

    file_handle.write(bytes,size);
    file_handle.close();
    delete[] bytes;
}

queueFile* File_System_Manager::readFile(std::string loc) {
    queueFile* file = new queueFile();

    std::string file_drive = loc.substr(0, loc.find("/"));
    systemDebug("Retrieving file on drive "+file_drive,_system_core->queues.debug_manager);
    File file_handle;

    if (file_drive == INTERNAL_STORAGE) {
        std::string file = loc.substr(std::string("local:").length());
        systemDebug("Retrieving file at "+file,_system_core->queues.debug_manager);
        file_handle = LittleFS.open(file.c_str(),FILE_READ);
    } else if (file_drive == EXTERNAL_STORAGE) {
        std::string file = loc.substr(std::string("SD:").length());
        systemDebug("Retrieving file at "+file,_system_core->queues.debug_manager);
        file_handle = SD.open(file.c_str(),FILE_READ);
    }
    if (!file_handle) {
        systemDebug("Unable to locate requested file!",_system_core->queues.debug_manager);
        return file;
    }
    size_t file_size = file_handle.size();
    uint8_t* data = new uint8_t[file_size];
    if (file_handle.read(data,file_size) != file_size) {
        systemDebug("Error reading full file",_system_core->queues.debug_manager);
        delete[] data;
        file_handle.close();
        file->data = nullptr;
        file->size = 0;
        return file;
    }
    file->data = data;
    file->size = file_handle.size();
    file_handle.close();
    return file;
};

void File_System_Manager::getAppFiles(char apps[MAX_ELF_FILES][FILENAME_MAX]) {
    File apps_folder = SD.open("/Apps");
    if (!apps_folder) {
        systemDebug("Apps folder not found",_system_core->queues.debug_manager);
    }
    File file = apps_folder.openNextFile();
    int i = 0;
    while (file && i < MAX_ELF_FILES) {
        if (!file.isDirectory()) {
            String file_name = file.name();
            if (file_name.endsWith(".app")) {
                file_name.remove(file_name.length()-4);
                file_name.toCharArray(apps[i],FILENAME_MAX);
                i++;
            }
        }
        file.close();
        file = file.openNextFile();
    }
}

std::string* File_System_Manager::readFileSystem(bool int_ext) {
    std::string* directory_string = new std::string("Directory Structure:");
    File current_directory;
    if (int_ext) {
        current_directory = LittleFS.open("/");  
    } else if (!int_ext) {
        current_directory = SD.open("/");
    }

    File file = current_directory.openNextFile();

    while (file) {
        String temp = file.name();
        if (file.isDirectory()) {
            temp = String("\n") + "{DIR} " + temp;
        } else {
            temp += "\n";
        }
        directory_string->append(temp.c_str());

        file = current_directory.openNextFile();
    }

    systemDebug(*directory_string,_system_core->queues.debug_manager);
    return directory_string;
}