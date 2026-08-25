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
        printf("ai-destroyer v1.0.0 by barsik0396\n");
        printf("usage: %s [--install | --uninstall | --help | --version]\n");
        printf("commands:\n");
        printf("--install      install ai-destroyer\n");
        printf("--uninstall    uninstall ai-destroyer\n");
        printf("--help         show this help\n");
        printf("--version      show version\n");
        exit(0);
    } else if (argv1 != NULL &&
               strcmp(argv1, "--version") == 0) {
        printf("ai-destroyer v1.0.0 by barsik0396\n");
        printf("compilation date and time: %s, %s\n", __DATE__, __TIME__);
        exit(0);
    }
}