#include "include/claude.h"
#include "../etc/include/expanduser.h"
#include <stdbool.h> // bool
#include <unistd.h> // access

// checks is claude code installed
bool claude_found() {
    if (access(expanduser("~/.local/bin/claude"), F_OK) == 0) {
        return true;
    } else {
        return false;
    }
}