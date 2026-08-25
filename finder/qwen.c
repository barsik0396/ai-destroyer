#include "include/qwen.h"
#include "../etc/include/expanduser.h"
#include <stdbool.h> // bool
#include <unistd.h> // access

// checks is qwen installed
bool qwen_found() {
    if (access(expanduser("~/.local/bin/qwen"), F_OK) == 0) {
        return true;
    } else {
        return false;
    } // if access
} // qwen_found