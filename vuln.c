#include <stdint.h>
#include <stdio.h>
#include <string.h>

void handle_input(const char *input, int show_sp) {
    char buf[64];
    if (show_sp) {
        printf("buf address: %p\n", (void *)buf);
    }
#ifdef SAFE
    snprintf(buf, sizeof(buf), "%s", input);
#else
    /* Deliberately unsafe for controlled VM lab observation only */
    strcpy(buf, input);
#endif
    printf("Input: %s\n", buf);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s [--show-sp] <input>\n", argv[0]);
        return 1;
    }
    if (argc >= 3 && strcmp(argv[1], "--show-sp") == 0) {
        handle_input(argv[2], 1);
    } else {
        handle_input(argv[1], 0);
    }
    return 0;
}
