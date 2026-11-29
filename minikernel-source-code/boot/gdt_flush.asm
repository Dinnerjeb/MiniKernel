; ============================================================================
; gdt_flush - GDT'yi yükleyip segment registers'ını sıfırlar
; ============================================================================

global gdt_flush
extern gp

section .text

gdt_flush:
    lgdt [gp]                                       ; GDT'i yükle

    mov ax, 0x10                                    ; Data segment selector
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    ; CS'yi far jump ile güncelle (CS sadece far jump/call ile değişir)
    jmp 0x08:.flush_cs                              ; 0x08 = Code segment selector

.flush_cs:
    ret