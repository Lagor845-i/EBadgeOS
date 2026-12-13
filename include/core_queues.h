#pragma once

#include "config.h"
#include "core_queue_data_types.h"
#include "os_string.h"
#include <Arduino.h>

//Application Manager Operations

#define BOOT_APP_FILE 0

//Audio Manager Operations

#define PLAY_SOUND 0

//Debug Operations

#define Print_System_Debug 0
#define Print_App_Debug 1
#define Toggle_Debug 2

//Display Operations

#define Reset_Display 1
#define Update_Display 2
#define Draw_Line 3
#define Draw_Pixel 4
#define Draw_Pixels 5
#define Draw_Circle 6
#define Draw_Rectangle 7
#define Draw_Arc 8
#define Draw_Ellipse 9
#define Draw_Gradient_Line 10
#define Fill_Screen 11

#define Draw_Float 20
#define Draw_String 21

#define Draw_PNG 12
#define Draw_JPG 13

#define Display_Notification 25
#define Display_Error 26

//Input Operations

#define Change_Input_Polling_Rate 0

//File System Operations

#define READ_FILE 0
#define WRITE_TO_FILE 1
#define APPEND_TO_FILE 2
#define GET_CARD_SIZE 3

//Wifi Network Operations

#define Connect_To_Known_Network 0
#define Connect_To_New_Network 1
#define Disconnect_From_Network 2
#define Configure_Auto_Connect 3
#define Start_Local_Ap 4
#define Disable_Local_Ap 5
#define Airplane_Mode 6

#define Start_ESP_NOW 10
#define Connect_Over_ESP_NOW 11
#define Stop_ESP_NOW 12
#define Send_Over_ESP_NOW 13
#define Recieve_Over_ESP_NOW 14

#define Add_Download_In_Background 25
#define Pull_Server_Data 26

//Memory Operations

#define OS_MALLOC 0
#define OS_FREE 1
#define OS_FREE_ALL 2

//Queue Senders

#define FROM_APPLICATION 0
#define FROM_Application_Manager 1
#define FROM_Audio_Manager 2
#define FROM_Bluetooth_Manager 3
#define FROM_Debug_Manager 4
#define FROM_Display_Manager 5
#define FROM_File_System_Manager 6
#define FROM_Input_Manager 7
#define FROM_Led_Manager 8
#define FROM_Stats_Manager 9
#define FROM_Wifi_Manager 10
#define FROM_Memory_Manager 11

//External System Values

#define RECEIVE_FILE_OUTGOING 100
#define OS_MALLOC_OUTGOING 120

struct queuePacket {
    QueueHandle_t sender;
    uint8_t operation;
    void* data;
};

struct systemQueues {
    QueueHandle_t application_manager = xQueueCreate(QUEUESIZEAPPLICATION,sizeof(queuePacket*));
    QueueHandle_t audio_manager = xQueueCreate(QUEUESIZEAUDIO,sizeof(queuePacket*));
    QueueHandle_t bluetooth_manager = xQueueCreate(QUEUESIZEBLUETOOTH,sizeof(queuePacket*));
    QueueHandle_t debug_manager = xQueueCreate(QUEUESIZEDEBUG,sizeof(queuePacket*));
    QueueHandle_t display_manager = xQueueCreate(QUEUESIZEDISPLAY,sizeof(queuePacket*));
    QueueHandle_t file_system_manager = xQueueCreate(QUEUESIZEFILESYSTEM,sizeof(queuePacket*));
    QueueHandle_t input_manager = xQueueCreate(QUEUESIZEINPUT,sizeof(queuePacket*));
    QueueHandle_t led_manager = xQueueCreate(QUEUESIZELED,sizeof(queuePacket*));
    QueueHandle_t stats_manager = xQueueCreate(QUEUESIZESTATS,sizeof(queuePacket*));
    QueueHandle_t wifi_manager = xQueueCreate(QUEUESIZEWIFI,sizeof(queuePacket*));
    QueueHandle_t memory_manager = xQueueCreate(QUEUESIZEMEMORY,sizeof(queuePacket*));
};

void systemDebug(std::string text,QueueHandle_t debug_queue);

void systemNotification(std::string text,QueueHandle_t display_queue);