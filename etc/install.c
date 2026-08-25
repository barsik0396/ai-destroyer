#include "include/install.h"
#include <stdio.h> // printf
#include <unistd.h> // access
#include <stdlib.h> // exit
#include <sys/stat.h> // chmod
#include "include/expanduser.h"

void install(char *argv0) {
    if (access(expanduser("~/.local/bin/ai-destroyer"), F_OK) == 0) { // if binary exists
        printf("Binary exists!\n");
        exit(1);
    } // if access

    if (access(argv0, F_OK) != 0) { // if binary does not exist
        printf("Binary does not exist!\n");
        exit(1);
    } // if access

    // cp binary to ~/.local/bin
    // 1. open current binary
    FILE *src = fopen(argv0, "rb");
    if (src == NULL) { // if fopen fails
        printf("Failed to open source binary!\n");
        exit(1);
    } // if src
    FILE *dst = fopen(expanduser("~/.local/bin/ai-destroyer"), "wb");
    if (dst == NULL) { // if fopen fails
        printf("Failed to open destination binary!\n");
        fclose(src);
        exit(1);
    } // if dst
    // 2. write to dest binary
    char buffer[999999];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0 ) {
        if(fwrite(buffer, 1, bytes, dst) != bytes) {
            printf("Failed to write to destination binary!\n");
            fclose(src);
            fclose(dst);
            exit(1);
        }
    } // while fread
    // 3. chmod dest binary
    if (chmod(expanduser("~/.local/bin/ai-destroyer"), 0755) != 0) {
        printf("Failed to chmod destination binary!\n");
        fclose(src);
        fclose(dst);
        exit(1);
    } // if chmod
    // closes files
    fclose(src);
    fclose(dst);
    printf("\x1b[32;1mInstalled successfully!\x1b[0m\n");
} // void install

void uninstall() {
    if (access(expanduser("~/.local/bin/ai-destroyer"), F_OK) != 0) { // if binary does not exist
        printf("Binary does not exist!\n");
        exit(1);
    } // if access

    if (remove(expanduser("~/.local/bin/ai-destroyer")) != 0) { // if remove fails
        printf("Failed to remove binary!\n");
        exit(1);
    } // if remove
    printf("\x1b[32;1mUninstalled successfully!\x1b[0m\n");
} // void uninstall