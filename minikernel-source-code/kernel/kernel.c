/* ============================================================================
   MiniKernel - Ana Çekirdek Dosyası
   x86-32, GRUB Multiboot, C + Assembly
   ============================================================================ */

#include "vga.h"
#include "shell.h"
#include "mem.h"
#include "idt.h"

/* Çekirdek giriş noktası (boot.asm'den çağrılır) */
/* EAX = multiboot magic, EBX = multiboot_info_t pointer */
void kernel_main(unsigned long magic, unsigned long addr) {
    /* VGA ekranını başlat */
    vga_initialize();

    /* Bellek bilgilerini başlat (multiboot'dan) */
    mem_init(magic, addr);

    /* IDT'yi başlat (exception handler'lar için) */
    idt_init();

    /* Hoş geldin mesajı */
    vga_writestring("MiniKernel 0.1\n");
    vga_writestring("OS:      x86 (32-bit)\n");
    vga_writestring("Arch:    GRUB / Multiboot\n");
    vga_writestring("Boot:    VGA text 80x25\n");
    vga_writestring("Memory:  built-in (educational)\n");
    vga_writestring("Display: pangolin!\n");
    vga_writestring("\n");
    vga_writestring("MiniKernel started!\n");
    vga_writestring("Type 'help' for commands.\n");
    vga_writestring("\n");

    /* Shell'i başlat (bu döngü sona ermez) */
    shell_init();
    shell_run();

    /* Buraya asla gelinmez ama derleyici uyarısı için: */
    while (1) {
        __asm__ volatile ("hlt");
    }
}