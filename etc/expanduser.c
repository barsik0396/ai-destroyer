#include "include/expanduser.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>

char* expanduser(const char* path) {
    if (!path || path[0] != '~') {
        char* result = malloc(strlen(path) + 1);
        if (result) {
            strcpy(result, path);
        }
        return result;
    }

    const char* home;
    const char* rest = path + 1;

    if (path[1] == '\0' || path[1] == '/') {
        home = getenv("HOME");
        if (!home) {
            struct passwd* pw = getpwuid(getuid());
            if (!pw) {
                return NULL;
            }
            home = pw->pw_dir;
        }
    }
    else {
        char username[256];
        const char* slash = strchr(path, '/');
        size_t len;

        if (slash) {
            len = slash - path - 1;
            rest = slash;
        } else {
            len = strlen(path) - 1;
            rest = "";
        }

        if (len >= sizeof(username)) {
            return NULL; // username is too long
        }

        strncpy(username, path + 1, len);
        username[len] = '\0';

        struct passwd* pw = getpwnam(username);
        if (!pw) {
            return NULL; // user not found
        }

        home = pw->pw_dir;
    }

    // build result
    size_t home_len = strlen(home);
    size_t rest_len = strlen(rest);
    char* result = malloc(home_len + rest_len + 1);

    if (result) {
        strcpy(result, home);
        strcpy(result + home_len, rest);
    }

    return result;
}