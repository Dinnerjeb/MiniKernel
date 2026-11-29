#ifndef VGA_H
#define VGA_H

#include <stddef.h>

/* VGA text mode bellek adresi */
#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

/* Renk kodları (VGA attribute byte) */
#define VGA_COLOR_BLACK 0
#define VGA_COLOR_BLUE 1
#define VGA_COLOR_GREEN 2
#define VGA_COLOR_CYAN 3
#define VGA_COLOR_RED 4
#define VGA_COLOR_MAGENTA 5
#define VGA_COLOR_BROWN 6
#define VGA_COLOR_LIGHT_GREY 7
#define VGA_COLOR_DARK_GREY 8
#define VGA_COLOR_LIGHT_BLUE 9
#define VGA_COLOR_LIGHT_GREEN 10
#define VGA_COLOR_LIGHT_CYAN 11
#define VGA_COLOR_LIGHT_RED 12
#define VGA_COLOR_LIGHT_MAGENTA 13
#define VGA_COLOR_LIGHT_BROWN 14
#define VGA_COLOR_WHITE 15

/* VGA attribute byte hesapla */
static inline unsigned char vga_entry_color(unsigned char fg, unsigned char bg) {
    return fg | bg << 4;
}

/* VGA giriş (karakter + renk) */
static inline unsigned short vga_entry(unsigned char uc, unsigned char color) {
    return (unsigned short) uc | (unsigned short) color << 8;
}

/* Global VGA durumu */
extern size_t vga_row;
extern size_t vga_column;
extern unsigned char vga_color;
extern unsigned short* vga_buffer;

/* Fonksiyonlar */
void vga_initialize(void);
void vga_setcolor(unsigned char color);
void vga_putentryat(unsigned char c, unsigned char color, size_t x, size_t y);
void vga_putchar(char c);
void vga_write(const char* data, size_t size);
void vga_writestring(const char* data);
void vga_clear(void);
void vga_newline(void);

#endif /* VGA_H */