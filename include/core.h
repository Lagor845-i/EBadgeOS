#pragma once

#include "core_api.h"
#include "core_queues.h"

struct Core {   
    systemApi api{};
    systemQueues queues{};
};