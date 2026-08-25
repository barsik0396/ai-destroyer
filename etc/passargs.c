#include "include/passargs.h"
#include <stdlib.h> // exit
#include <string.h> // strcmp
#include <stdio.h> // printf

#include "include/install.h"

void passargs(char *argv0, char *argv1) {
    if (argv1 != NULL &&
        strcmp(argv1, "--install") == 0) {
        install(argv0);
        exit(0);
    } else if (argv1 != NULL &&
               strcmp(argv1, "--uninstall") == 0) {
        uninstall();
        exit(0);
    } else if (argv1 != NULL &&
               strcmp(argv1, "--reinstall") == 0) {
        uninstall();
        install(argv0);
        exit(0);
    } else if (argv1 != NULL &&
               strcmp(argv1, "--help") == 0) {
        printf("Usage: %s [--install | --uninstall | --reinstall | --help | --version]\n", argv0);
        exit(0);
    } else if (argv1 != NULL &&
               strcmp(argv1, "--version") == 0) {
        printf("ai-destroyer v1.0.0 by barsik0396\n");
        exit(0);
    }
}