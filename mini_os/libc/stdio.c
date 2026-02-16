#include "stdio.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_COLOR 0x0F

static unsigned short* const VGA_BUFFER = (unsigned short*)0xB8000;
static int cursor_row = 0;
static int cursor_col = 0;

static unsigned short vga_entry(char c, unsigned char color) {
    return (unsigned short)color << 8 | (unsigned char)c;
}

static void scroll_if_needed(void) {
    if (cursor_row < VGA_HEIGHT) {
        return;
    }

    for (int r = 1; r < VGA_HEIGHT; r++) {
        for (int c = 0; c < VGA_WIDTH; c++) {
            VGA_BUFFER[(r - 1) * VGA_WIDTH + c] = VGA_BUFFER[r * VGA_WIDTH + c];
        }
    }

    for (int c = 0; c < VGA_WIDTH; c++) {
        VGA_BUFFER[(VGA_HEIGHT - 1) * VGA_WIDTH + c] = vga_entry(' ', VGA_COLOR);
    }

    cursor_row = VGA_HEIGHT - 1;
}

void clear_screen(void) {
    for (int r = 0; r < VGA_HEIGHT; r++) {
        for (int c = 0; c < VGA_WIDTH; c++) {
            VGA_BUFFER[r * VGA_WIDTH + c] = vga_entry(' ', VGA_COLOR);
        }
    }
    cursor_row = 0;
    cursor_col = 0;
}

void print_char(char c) {
    if (c == '\n') {
        cursor_col = 0;
        cursor_row++;
        scroll_if_needed();
        return;
    }

    if (c == '\b') {
        if (cursor_col > 0) {
            cursor_col--;
        } else if (cursor_row > 0) {
            cursor_row--;
            cursor_col = VGA_WIDTH - 1;
        }
        VGA_BUFFER[cursor_row * VGA_WIDTH + cursor_col] = vga_entry(' ', VGA_COLOR);
        return;
    }

    VGA_BUFFER[cursor_row * VGA_WIDTH + cursor_col] = vga_entry(c, VGA_COLOR);
    cursor_col++;

    if (cursor_col >= VGA_WIDTH) {
        cursor_col = 0;
        cursor_row++;
        scroll_if_needed();
    }
}

void print(const char* str) {
    while (*str) {
        print_char(*str++);
    }
}

void print_int(int32_t value) {
    char buf[12];
    int i = 0;

    if (value == 0) {
        print_char('0');
        return;
    }

    if (value < 0) {
        print_char('-');
        if (value == (int32_t)0x80000000) {
            print("2147483648");
            return;
        }
        value = -value;
    }

    while (value > 0) {
        buf[i++] = (char)('0' + (value % 10));
        value /= 10;
    }

    while (i > 0) {
        print_char(buf[--i]);
    }
}
