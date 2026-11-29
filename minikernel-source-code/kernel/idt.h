#ifndef IDT_H
#define IDT_H

#include <stddef.h>

#define IDT_ENTRIES 256

/* IDT giriş yapısı */
struct idt_entry {
    unsigned short base_lo;
    unsigned short sel;        /* Kernel segment selector */
    unsigned char always0;     /* Her zaman 0 */
    unsigned char flags;       /* Type attributes */
    unsigned short base_hi;
} __attribute__((packed));

/* IDT pointer (lidt için) */
struct idt_ptr {
    unsigned short limit;
    unsigned int base;
} __attribute__((packed));

/* Fonksiyonlar */
void idt_init(void);
void idt_set_gate(unsigned char num, unsigned long base, unsigned short sel, unsigned char flags);

#endif /* IDT_H */