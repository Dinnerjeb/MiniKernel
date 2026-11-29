#include "vga.h"

size_t vga_row;
size_t vga_column;
unsigned char vga_color;
unsigned short* vga_buffer;

void vga_initialize(void) {
    vga_row = 0;
    vga_column = 0;
    vga_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
    vga_buffer = (unsigned short*) VGA_ADDRESS;

    /* Ekranı temizle */
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t index = y * VGA_WIDTH + x;
            vga_buffer[index] = vga_entry(' ', vga_color);
        }
    }
}

void vga_setcolor(unsigned char color) {
    vga_color = color;
}

void vga_putentryat(unsigned char c, unsigned char color, size_t x, size_t y) {
    const size_t index = y * VGA_WIDTH + x;
    vga_buffer[index] = vga_entry(c, color);
}

void vga_putchar(char c) {
    if (c == '\n') {
        vga_column = 0;
        if (++vga_row >= VGA_HEIGHT) {
            vga_row = 0;
        }
        return;
    }

    vga_putentryat(c, vga_color, vga_column, vga_row);
    if (++vga_column >= VGA_WIDTH) {
        vga_column = 0;
        if (++vga_row >= VGA_HEIGHT) {
            vga_row = 0;
        }
    }
}

void vga_write(const char* data, size_t size) {
    for (size_t i = 0; i < size; i++) {
        vga_putchar(data[i]);
    }
}

static size_t string_length(const char* s) {
    size_t len = 0;
    while (s[len]) {
        len++;
    }
    return len;
}

void vga_writestring(const char* data) {
    vga_write(data, string_length(data));
}


void vga_clear(void) {
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t index = y * VGA_WIDTH + x;
            vga_buffer[index] = vga_entry(' ', vga_color);
        }
    }
    vga_row = 0;
    vga_column = 0;
}

void vga_newline(void) {
    vga_putchar('\n');
}