#include "keyboard.h"
#include "vga.h"

int keyboard_shift_pressed = 0;
int keyboard_caps_lock = 0;

/* I/O port okuma (inline assembly) - forward declaration */
static unsigned char inb(unsigned short port);

/* PS/2 bekle (status port'tan input buffer boş olana kadar) */
static void keyboard_wait(void) {
    volatile unsigned int timeout = 0xFFFF;
    while (timeout--) {
        if ((inb(KEYBOARD_STATUS_PORT) & 0x01) == 0x01) {
            return;
        }
    }
}

/* PS/2'den bayt oku */
static unsigned char keyboard_read(void) {
    keyboard_wait();
    return inb(KEYBOARD_DATA_PORT);
}

/* I/O port okuma (inline assembly) */
static unsigned char inb(unsigned short port) {
    unsigned char ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "d"(port));
    return ret;
}

/* US QWERTY scan code tablo (basılı tuş) */
static const char scancode_ascii[] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0,
    '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' ',
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

/* Shiftli US QWERTY scan code tablo */
static const char scancode_ascii_shift[] = {
    0,  27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~', 0,
    '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0, '*', 0, ' ',
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

void keyboard_init(void) {
    /* Klavye çöz etkin (basit polling modu) */
    keyboard_shift_pressed = 0;
    keyboard_caps_lock = 0;
}

int keyboard_key_pressed(void) {
    /* Status port'tan output buffer full bit'ini kontrol et (bit 0) */
    return (inb(KEYBOARD_STATUS_PORT) & 0x01);
}

char keyboard_getchar(void) {
    while (!keyboard_key_pressed()) {
        /* CPU'yu dinlendir */
        __asm__ volatile ("hlt");
    }

    unsigned char scancode = keyboard_read();

    /* Release tuşu (bit 7 set) - görmezden gel */
    if (scancode & 0x80) {
        unsigned char release_code = scancode & 0x7F;
        /* Shift release */
        if (release_code == 0x2A || release_code == 0x36) {
            keyboard_shift_pressed = 0;
        }
        return 0;
    }

    /* Shift basılı */
    if (scancode == 0x2A || scancode == 0x36) {
        keyboard_shift_pressed = 1;
        return 0;
    }

    /* Caps Lock (0x3A) */
    if (scancode == 0x3A) {
        keyboard_caps_lock = !keyboard_caps_lock;
        return 0;
    }

    /* ASCII'ye çevir */
    if (scancode < sizeof(scancode_ascii)) {
        char c;
        if (keyboard_shift_pressed) {
            c = scancode_ascii_shift[scancode];
        } else {
            c = scancode_ascii[scancode];
        }

        /* Caps Lock büyük harf yapar */
        if (keyboard_caps_lock && c >= 'a' && c <= 'z') {
            c = c - 'a' + 'A';
        }

        return c;
    }

    return 0;
}