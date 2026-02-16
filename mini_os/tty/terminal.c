#include "terminal.h"
#include "../drivers/keyboard.h"
#include "../libc/stdio.h"

void readline(char* buffer, int max_len) {
    int i = 0;

    while (1) {
        char c = keyboard_getchar();

        if (c == '\n' || c == '\r') {
            print_char('\n');
            buffer[i] = '\0';
            return;
        }

        if (c == '\b') {
            if (i > 0) {
                i--;
                print_char('\b');
                print_char(' ');
                print_char('\b');
            }
            continue;
        }

        if (i < max_len - 1) {
            buffer[i++] = c;
            print_char(c);
        }
    }
}
