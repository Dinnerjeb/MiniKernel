#include "idt.h"
#include "vga.h"

/* IDT girişleri */
struct idt_entry idt[IDT_ENTRIES];

/* IDT pointer */
struct idt_ptr idtp;

/* Exception handler fonksiyonları (C'de) */
extern void exception_handler_0(void);   /* Divide By Zero */
extern void exception_handler_1(void);   /* Debug */
extern void exception_handler_2(void);   /* NMI */
extern void exception_handler_3(void);   /* Breakpoint */
extern void exception_handler_4(void);   /* Overflow */
extern void exception_handler_5(void);   /* Bound Range Exceeded */
extern void exception_handler_6(void);   /* Invalid Opcode */
extern void exception_handler_7(void);   /* Device Not Available */
extern void exception_handler_8(void);   /* Double Fault */
extern void exception_handler_9(void);   /* Coprocessor Segment Overrun */
extern void exception_handler_10(void);  /* Invalid TSS */
extern void exception_handler_11(void);  /* Segment Not Present */
extern void exception_handler_12(void);  /* Stack Segment Fault */
extern void exception_handler_13(void);  /* General Protection Fault */
extern void exception_handler_14(void);  /* Page Fault */
extern void exception_handler_15(void);  /* Reserved */
extern void exception_handler_16(void);  /* x87 FPU Floating-Point Error */
extern void exception_handler_17(void);  /* Alignment Check */
extern void exception_handler_18(void);  /* Machine Check */
extern void exception_handler_19(void);  /* SIMD Floating-Point Exception */

/* Assembly wrapper'lar - her biri exception_common'u çağırır */
#define EXCEPTION_WRAPPER(num)                                                    \
    void exception_handler_##num(void) {                                          \
        exception_common(num);                                                    \
    }

EXCEPTION_WRAPPER(0)
EXCEPTION_WRAPPER(1)
EXCEPTION_WRAPPER(2)
EXCEPTION_WRAPPER(3)
EXCEPTION_WRAPPER(4)
EXCEPTION_WRAPPER(5)
EXCEPTION_WRAPPER(6)
EXCEPTION_WRAPPER(7)
EXCEPTION_WRAPPER(8)
EXCEPTION_WRAPPER(9)
EXCEPTION_WRAPPER(10)
EXCEPTION_WRAPPER(11)
EXCEPTION_WRAPPER(12)
EXCEPTION_WRAPPER(13)
EXCEPTION_WRAPPER(14)
EXCEPTION_WRAPPER(15)
EXCEPTION_WRAPPER(16)
EXCEPTION_WRAPPER(17)
EXCEPTION_WRAPPER(18)
EXCEPTION_WRAPPER(19)

/* Ortak exception handler */
void exception_common(unsigned int num) {
    vga_writestring("\n*** EXCEPTION ");
    char buf[4];
    buf[0] = '0' + num / 100;
    buf[1] = '0' + (num / 10) % 10;
    buf[2] = '0' + num % 10;
    buf[3] = '\0';
    vga_write(buf, 3);
    vga_writestring(" ***\n");
    vga_writestring("System halted.\n");

    /* Sonsuz döngü */
    while (1) {
        __asm__ volatile ("hlt");
    }
}

/* IDT girişini ayarla */
void idt_set_gate(unsigned char num, unsigned long base, unsigned short sel, unsigned char flags) {
    idt[num].base_lo = (base & 0xFFFF);
    idt[num].base_hi = (base >> 16) & 0xFFFF;
    idt[num].sel = sel;
    idt[num].always0 = 0;
    idt[num].flags = flags;
}

/* IDT'yi yükle (assembly'den) */
extern void idt_load(void);

void idt_init(void) {
    idtp.limit = (sizeof(struct idt_entry) * IDT_ENTRIES) - 1;
    idtp.base = (unsigned int)&idt;

    /* Tüm girişleri sıfırla */
    for (int i = 0; i < IDT_ENTRIES; i++) {
        idt_set_gate(i, 0, 0, 0);
    }

    /* Exception handler'ları kur (0x08 = Code segment selector, 0x8E = Present, Ring 0, 32-bit interrupt gate) */
    idt_set_gate(0, (unsigned long)exception_handler_0, 0x08, 0x8E);
    idt_set_gate(1, (unsigned long)exception_handler_1, 0x08, 0x8E);
    idt_set_gate(2, (unsigned long)exception_handler_2, 0x08, 0x8E);
    idt_set_gate(3, (unsigned long)exception_handler_3, 0x08, 0x8E);
    idt_set_gate(4, (unsigned long)exception_handler_4, 0x08, 0x8E);
    idt_set_gate(5, (unsigned long)exception_handler_5, 0x08, 0x8E);
    idt_set_gate(6, (unsigned long)exception_handler_6, 0x08, 0x8E);
    idt_set_gate(7, (unsigned long)exception_handler_7, 0x08, 0x8E);
    idt_set_gate(8, (unsigned long)exception_handler_8, 0x08, 0x8E);
    idt_set_gate(9, (unsigned long)exception_handler_9, 0x08, 0x8E);
    idt_set_gate(10, (unsigned long)exception_handler_10, 0x08, 0x8E);
    idt_set_gate(11, (unsigned long)exception_handler_11, 0x08, 0x8E);
    idt_set_gate(12, (unsigned long)exception_handler_12, 0x08, 0x8E);
    idt_set_gate(13, (unsigned long)exception_handler_13, 0x08, 0x8E);
    idt_set_gate(14, (unsigned long)exception_handler_14, 0x08, 0x8E);
    idt_set_gate(15, (unsigned long)exception_handler_15, 0x08, 0x8E);
    idt_set_gate(16, (unsigned long)exception_handler_16, 0x08, 0x8E);
    idt_set_gate(17, (unsigned long)exception_handler_17, 0x08, 0x8E);
    idt_set_gate(18, (unsigned long)exception_handler_18, 0x08, 0x8E);
    idt_set_gate(19, (unsigned long)exception_handler_19, 0x08, 0x8E);

    idt_load();
}