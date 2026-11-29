#include "mem.h"
#include "vga.h"

/* Multiboot bellek haritası başlangıcı (GRUB tarafından verilir) */
static multiboot_memory_map_t* mmap_addr = 0;
static unsigned int mmap_length = 0;

/* Multiboot bayrakları (flags alanında) */
#define MULTIBOOT_INFO_MEMORY 0x0001
#define MULTIBOOT_INFO_MMAP 0x000040

/* Multiboot info yapısı (sadece ihtiyacımız olan kısımlar) */
typedef struct {
    unsigned int flags;
    unsigned int mem_lower;
    unsigned int mem_upper;
    unsigned int mmap_length;
    unsigned int mmap_addr;
} multiboot_info_t;

void mem_init(unsigned int magic, unsigned int addr) {
    /* Sadece multiboot ile başlatıldıysa bellek bilgilerini al */
    if (magic != 0x1BADB002) {
        return;
    }

    multiboot_info_t* info = (multiboot_info_t*) addr;

    if (info->flags & MULTIBOOT_INFO_MMAP) {
        mmap_addr = (multiboot_memory_map_t*) info->mmap_addr;
        mmap_length = info->mmap_length;
    }
}

void mem_show(void) {
    vga_writestring("Upper memory: ");

    if (mmap_addr && mmap_length > 0) {
        unsigned int total_kb = 0;
        unsigned int remaining = mmap_length;

        while (remaining > 0 && mmap_addr->size > 0) {
            if (mmap_addr->type == 1) { /* Usable RAM */
                total_kb += (mmap_addr->length_low / 1024);
            }
            remaining -= (mmap_addr->size + 4);
            mmap_addr = (multiboot_memory_map_t*) ((unsigned int)mmap_addr + mmap_addr->size + 4);
        }

        /* Sayıyı string'e çevir */
        char buf[16];
        int i = 0;
        if (total_kb == 0) {
            vga_putchar('0');
        } else {
            while (total_kb > 0) {
                buf[i++] = '0' + (total_kb % 10);
                total_kb /= 10;
            }
            while (i > 0) {
                vga_putchar(buf[--i]);
            }
        }
        vga_writestring(" KB usable\n");
    } else {
        vga_writestring("Bilgi yok\n");
    }
}