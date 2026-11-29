; ============================================================================
; GDT - Global Descriptor Table
; ============================================================================

section .data

gdt_start:
    dd 0x0                                          ; Null descriptor
    dd 0x0

gdt_code:                                           ; Code descriptor (0x08)
    dw 0xFFFF                                       ; Limit 15:0
    dw 0x0                                          ; Base 15:0
    db 0x0                                          ; Base 23:16
    db 10011010b                                    ; Access: Present, Ring 0, Code, Executable, Readable
    db 11001111b                                    ; Flags + Limit 19:16 (4KB granularity, 32-bit)
    db 0x0                                          ; Base 31:24

gdt_data:                                           ; Data descriptor (0x10)
    dw 0xFFFF                                       ; Limit 15:0
    dw 0x0                                          ; Base 15:0
    db 0x0                                          ; Base 23:16
    db 10010010b                                    ; Access: Present, Ring 0, Data, Writable
    db 11001111b                                    ; Flags + Limit 19:16
    db 0x0                                          ; Base 31:24

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1                      ; Limit
    dd gdt_start                                    ; Base

; Constants
CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start

section .text
global gdt_load
extern gdt_flush

gdt_load:
    lgdt [gdt_descriptor]                           ; Load GDT
    ret