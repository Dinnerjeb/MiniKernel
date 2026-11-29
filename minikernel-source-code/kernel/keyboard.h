#ifndef KEYBOARD_H
#define KEYBOARD_H

/* PS/2 Klavye portları */
#define KEYBOARD_DATA_PORT 0x60
#define KEYBOARD_STATUS_PORT 0x64

/* Klavye durumu */
extern int keyboard_shift_pressed;
extern int keyboard_caps_lock;

/* Fonksiyonlar */
void keyboard_init(void);
char keyboard_getchar(void);
int keyboard_key_pressed(void);

#endif /* KEYBOARD_H */