#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include <unistd.h>
#include <stdio.h>

int copy_path_to_clipboard(char path[]) {
    #if defined(_WIN32)
        FILE *pipe = _popen("clip", "w");
    #elif defined(__APPLE__)
        FILE *pipe = popen("pbcopy", "w");
    #elif defined(__linux__)
        FILE *pipe = popen("xclip -selection clipboard", "w");
    #else
        #error "Unsupported OS"
    #endif
    if (pipe == NULL) {
        return EXIT_FAILURE;
    }
    fprintf(pipe, "%s", path);
    pclose(pipe);
    return EXIT_SUCCESS;
}

int main() {
    char path[PATH_MAX];
    if (getcwd(path, sizeof path) == NULL) {
        perror("getcwd");
        return EXIT_FAILURE;
    }
    if (puts(path) == EOF) {
        perror("puts");
        return EXIT_FAILURE;
    }
    puts("Do you want to copy this path to clipboard? (y/n)");
    char decision;
    scanf(" %c", &decision);
    switch(decision) {
        case 'y':  {
            if (copy_path_to_clipboard(path) == EXIT_FAILURE) {
                perror("copy");
                return EXIT_FAILURE;
            } ;
            puts("copied!");
            break;
        }
        default: {}
    }
    return EXIT_SUCCESS;
}

