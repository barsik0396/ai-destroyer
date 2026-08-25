#include "include/copilot.h"
#include "../etc/include/expanduser.h"
#include <stdbool.h> // bool
#include <unistd.h> // access

// checks is copilot installed
bool copilot_found() {
    if (access(expanduser("~/.local/bin/copilot"), F_OK) == 0) {
        return true;
    } else {
        return false;
    } // if access
} // copilot_found