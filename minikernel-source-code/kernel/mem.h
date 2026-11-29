#ifndef MEM_H
#define MEM_H

#include <stddef.h>

/* Multiboot bellek haritası giriş yapısı */
typedef struct {
    unsigned int size;
    unsigned int base_addr_low;
    unsigned int base_addr_high;
    unsigned int length_low;
    unsigned int length_high;
    unsigned int type;
} __attribute__((packed)) multiboot_memory_map_t;

/* Fonksiyonlar */
void mem_init(unsigned int magic, unsigned int addr);
void mem_show(void);

#endif /* MEM_H */