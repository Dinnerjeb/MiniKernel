#include "gdt.h"

/* GDT girişleri */
struct gdt_entry gdt_entries[GDT_ENTRIES];

/* GDT pointer */
struct gdt_ptr gp;

/* Helper: tek bir GDT girişini ayarla */
static void gdt_set_gate(int num, unsigned long base, unsigned long limit, unsigned char access, unsigned char gran) {
    gdt_entries[num].base_low = (base & 0xFFFF);
    gdt_entries[num].base_middle = (base >> 16) & 0xFF;
    gdt_entries[num].base_high = (base >> 24) & 0xFF;

    gdt_entries[num].limit_low = (limit & 0xFFFF);
    gdt_entries[num].granularity = ((limit >> 16) & 0x0F) | (gran & 0xF0);

    gdt_entries[num].access = access;
}

/* Assembly'de tanımlanmış flush fonksiyonu */
extern void gdt_flush(void);

void gdt_init(void) {
    gp.limit = (sizeof(struct gdt_entry) * GDT_ENTRIES) - 1;
    gp.base = (unsigned int)&gdt_entries;

    /* Null descriptor (index 0) */
    gdt_set_gate(0, 0, 0, 0, 0);

    /* Code descriptor (index 1 = 0x08) */
    gdt_set_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF);  /* Present, Ring 0, Code, Executable, Readable */

    /* Data descriptor (index 2 = 0x10) */
    gdt_set_gate(2, 0, 0xFFFFFFFF, 0x92, 0xCF);  /* Present, Ring 0, Data, Writable */

    gdt_flush();
}