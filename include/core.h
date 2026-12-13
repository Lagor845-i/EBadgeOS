#pragma once

#include "core_api.h"
#include "core_queues.h"
#include "core_functions.h"

struct Core {   
    systemApi api{};
    systemQueues queues{};
    systemFunctions functions{};
};