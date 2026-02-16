#include "keyboard.h"
#include "../include/keymap.h"
#include "../include/types.h"

#define SCANCODE_LSHIFT 42
#define SCANCODE_RSHIFT 54
#define SCANCODE_RELEASE 0x80

static uint8_t inb(unsigned short port) {
    uint8_t value;
    __asm__ volatile("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static int keyboard_has_data(void) {
    return (inb(0x64) & 1) != 0;
}

static uint8_t keyboard_read_scancode(void) {
    while (!keyboard_has_data()) {
    }
    return inb(0x60);
}

char keyboard_getchar(void) {
    static int shift_pressed = 0;

    while (1) {
        uint8_t scancode = keyboard_read_scancode();
        uint8_t code = (uint8_t)(scancode & 0x7F);
        int is_release = (scancode & SCANCODE_RELEASE) != 0;

        if (code == SCANCODE_LSHIFT || code == SCANCODE_RSHIFT) {
            shift_pressed = !is_release;
            continue;
        }

        if (is_release || code >= 128) {
            continue;
        }

        if (shift_pressed) {
            if (keymap_shifted[code] != 0) {
                return keymap_shifted[code];
            }
        } else {
            if (keymap[code] != 0) {
                return keymap[code];
            }
        }
    }
}
