#include "core.h"
#include <vector>

class Memory_Manager {
    public:
        Memory_Manager(Core* system_core);
        void begin();

    private:
        Core* _system_core;
        std::vector<void*> allocated_memory;

        void* mem_alloc(size_t size);
        void mem_free(void* pointer);
        void mem_free_all();
        
};