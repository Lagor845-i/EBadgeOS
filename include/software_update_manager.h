#include "core.h"

class Software_Update_Manager {
    public:
        Software_Update_Manager();
        void begin(Core* system_core);

    private:
        void start_update_download();
        void start_update();
        bool check_for_update();
        std::string os_version();
        Core* _system_core;
};