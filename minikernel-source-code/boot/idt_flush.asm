; ============================================================================
; idt_load - IDT'yi yükler
; ============================================================================

global idt_load
extern idtp

section .text

idt_load:
    lidt [idtp]                                     ; IDT'i yükle
    ret