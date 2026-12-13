#pragma once

#include "core.h"

class Audio_Manager {
    public:
        Audio_Manager(Core* system_core);
        void playTone(unsigned int frequency,int ms);
        void begin();

    private:
        Core* _system_core;
};