ENTRY(_start)

SECTIONS
{
    /* Kernel 1 MB adresinden başlar (GRUB multiboot standartı) */
    . = 1M;

    .multiboot : {
        *(.multiboot)
    }

    .text : {
        *(.text)
    }

    .rodata : {
        *(.rodata)
    }

    .data : {
        *(.data)
    }

    .bss : {
        *(.bss)
    }
}