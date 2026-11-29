#ifndef GDT_H
#define GDT_H

#include <stddef.h>

#define GDT_ENTRIES 3

/* GDT giriş yapısı */
struct gdt_entry {
    unsigned short limit_low;
    unsigned short base_low;
    unsigned char base_middle;
    unsigned char access;
    unsigned char granularity;
    unsigned char base_high;
} __attribute__((packed));

/* GDT pointer (lgdt için) */
struct gdt_ptr {
    unsigned short limit;
    unsigned int base;
} __attribute__((packed));

/* Global GDT dizi ve pointer */
extern struct gdt_entry gdt_entries[GDT_ENTRIES];
extern struct gdt_ptr gp;

/* Fonksiyonlar */
void gdt_init(void);

#endif /* GDT_H */