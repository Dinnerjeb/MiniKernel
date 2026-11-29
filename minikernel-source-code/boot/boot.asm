; ============================================================================
; MiniKernel - Boot Loader (NASM, x86-32)
; ============================================================================

section .multiboot
align 4
    ; Multiboot header
    dd 0x1BADB002                              ; Magic number
    dd 0x00000003                              ; Flags: memory info + video mode
    dd -(0x1BADB002 + 0x00000003)              ; Checksum

section .bss
align 16
stack_bottom:
    resb 16384                                 ; 16 KB kernel stack
stack_top:

section .text
global _start
extern kernel_main
extern gdt_init

_start:
    ; Segment registers'ı sıfırla (GRUB tarafından verilen selector'lar)
    mov ax, 0x10                               ; Veri segmenti
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    ; Stack pointer'ı ayarla
    mov esp, stack_top

    ; Multiboot bilgileri EAX ve EBX'de gelir (GRUB tarafından)
    ; EAX = magic number, EBX = multiboot_info_t pointer

    ; GDT'yi yükle (segment registers'ını düzeltmek için)
    call gdt_init

    ; C çekirdeğini çağır
    push ebx                                   ; multiboot_info_t *
    push eax                                   ; magic number
    call kernel_main
    add esp, 8

    ; Sonsuz döngü (kernel_main dönmezse)
.hang:
    hlt
    jmp .hang