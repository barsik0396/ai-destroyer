#include <stdio.h> // printf; fflush; etc
#include <stdbool.h> // bool
#include <string.h> // strcmp
#include "finder/include/copilot.h"
#include "finder/include/claude.h"
#include "finder/include/qwen.h"
#include "etc/include/passargs.h"
#include "etc/include/expanduser.h"
#include "etc/include/rmtree.h"

int main(int argc, char *argv[]) {
    passargs(argv[0], argv[1]);
    printf("destroy EVERY AI? [y/n] ");
    fflush(stdout);
    char buffer[4]; // buffer to hold user input
    if (argc > 1 && strcmp(argv[1], "--yes") == 0) { // if --yes is passed, skip prompt
        buffer[0] = 'y';
        printf("y\n");
    } else {
        scanf("%s", buffer);
    }
    if (buffer[0] != 'y' && buffer[0] != 'Y') { // if not yes (y)
        printf("aborting\n");
        fflush(stdout);
        return 0;
    }
    /* CHECKS */
    // copilot
    printf("checking for github copilot ... ");
    fflush(stdout);
    static bool copilot = false;
    if (copilot_found()) {
        copilot = true;
        printf("FOUND\n");
        fflush(stdout);
    } else {
        printf("clean\n");
        fflush(stdout);
    }
    // claude code
    printf("checking for claude code ... ");
    fflush(stdout);
    static bool claude = false;
    if (claude_found()) {
        claude = true;
        printf("FOUND\n");
        fflush(stdout);
    } else {
        printf("clean\n");
        fflush(stdout);
    }
    // qwen code
    printf("checking for qwen code ... ");
    fflush(stdout);
    static bool qwen = false;
    if (qwen_found()) {
        qwen = true;
        printf("FOUND\n");
        fflush(stdout);
    } else {
        printf("clean\n");
        fflush(stdout);
    }
    /* UNINSTALLS */
    // copilot
    if (copilot) {
        printf("uninstalling github copilot ... ");
        fflush(stdout);
        if (remove(expanduser("~/.local/bin/copilot")) == 0) {
            printf("done\n");
            fflush(stdout);
        } else {
            printf("failed\n");
            fflush(stdout);
        }
    }
    // claude code
    if (claude) {
        printf("uninstalling claude code ... ");
        fflush(stdout);
        rmtree(expanduser("~/.local/share/claude"));
        printf("done\n");
        fflush(stdout);
    }
    // qwen code
    if (qwen) {
        printf("uninstalling qwen code ... ");
        fflush(stdout);
        if (remove(expanduser("~/.local/bin/qwen")) == 0) {
            printf("done\n");
            fflush(stdout);
        } else {
            printf("failed\n");
            fflush(stdout);
        }
    }
} // main