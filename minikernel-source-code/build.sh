#!/bin/bash
# ============================================================================
# MiniKernel Build Script
# WSL / Linux için
# ============================================================================

set -e

# Dizinler
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

# Derleyici ve araçlar
AS="nasm"

# Cross-compiler veya sistem gcc ile -m32
if command -v i686-elf-gcc &> /dev/null; then
    CC="i686-elf-gcc"
    LD="i686-elf-ld"
    M32_FLAG=""
    echo "Kullanılan derleyici: i686-elf-gcc (cross)"
else
    echo "i686-elf-gcc bulunamadı, sistem gcc -m32 denenecek..."
    CC="gcc"
    LD="ld"
    M32_FLAG="-m32"
    # gcc -m32 için multilib gerekli
    if ! gcc -m32 -E -x c /dev/null > /dev/null 2>&1; then
        echo "HATA: gcc -m32 desteklenmiyor. gcc-multilib kurun:"
        echo "  sudo apt install gcc-multilib"
        exit 1
    fi
fi

echo "=== MiniKernel Derleniyor ==="

# 1. Assembly dosyalarını derle
echo "[1/4] Assembly dosyaları derleniyor..."
$AS -f elf32 boot/boot.asm -o boot/boot.o
$AS -f elf32 boot/gdt.asm -o boot/gdt.o
$AS -f elf32 boot/gdt_flush.asm -o boot/gdt_flush.o
$AS -f elf32 boot/idt_flush.asm -o boot/idt_flush.o
$AS -f elf32 boot/exceptions.asm -o boot/exceptions.o

# 2. C dosyalarını derle
echo "[2/4] Kernel C dosyaları derleniyor..."
$CC -ffreestanding -fno-builtin -fno-exceptions -fno-leading-underscore \
    -nostdlib -nostartfiles -nodefaultlibs \
    -Wall -Wextra $M32_FLAG -I kernel \
    -c kernel/kernel.c -o kernel/kernel.o

$CC -ffreestanding -fno-builtin -fno-exceptions -fno-leading-underscore \
    -nostdlib -nostartfiles -nodefaultlibs \
    -Wall -Wextra $M32_FLAG -I kernel \
    -c kernel/vga.c -o kernel/vga.o

$CC -ffreestanding -fno-builtin -fno-exceptions -fno-leading-underscore \
    -nostdlib -nostartfiles -nodefaultlibs \
    -Wall -Wextra $M32_FLAG -I kernel \
    -c kernel/shell.c -o kernel/shell.o

$CC -ffreestanding -fno-builtin -fno-exceptions -fno-leading-underscore \
    -nostdlib -nostartfiles -nodefaultlibs \
    -Wall -Wextra $M32_FLAG -I kernel \
    -c kernel/keyboard.c -o kernel/keyboard.o

$CC -ffreestanding -fno-builtin -fno-exceptions -fno-leading-underscore \
    -nostdlib -nostartfiles -nodefaultlibs \
    -Wall -Wextra $M32_FLAG -I kernel \
    -c kernel/mem.c -o kernel/mem.o

$CC -ffreestanding -fno-builtin -fno-exceptions -fno-leading-underscore \
    -nostdlib -nostartfiles -nodefaultlibs \
    -Wall -Wextra $M32_FLAG -I kernel \
    -c kernel/gdt.c -o kernel/gdt.o

$CC -ffreestanding -fno-builtin -fno-exceptions -fno-leading-underscore \
    -nostdlib -nostartfiles -nodefaultlibs \
    -Wall -Wextra $M32_FLAG -I kernel \
    -c kernel/idt.c -o kernel/idt.o

# 3. Bağla (link)
echo "[3/4] Bağlanıyor (link)..."
if [ "$CC" = "i686-elf-gcc" ]; then
    $LD -T boot/linker.ld -o kernel.bin \
        boot/boot.o \
        boot/gdt.o \
        boot/gdt_flush.o \
        boot/idt_flush.o \
        boot/exceptions.o \
        kernel/kernel.o \
        kernel/vga.o \
        kernel/shell.o \
        kernel/keyboard.o \
        kernel/mem.o \
        kernel/gdt.o \
        kernel/idt.o
else
    # Sistem ld ile -m32 ve elf_i386 emulation
    $LD -m elf_i386 -T boot/linker.ld -o kernel.bin \
        boot/boot.o \
        boot/gdt.o \
        boot/gdt_flush.o \
        boot/idt_flush.o \
        boot/exceptions.o \
        kernel/kernel.o \
        kernel/vga.o \
        kernel/shell.o \
        kernel/keyboard.o \
        kernel/mem.o \
        kernel/gdt.o \
        kernel/idt.o
fi

# Multiboot kontrolü
echo "[4/4] Multiboot kontrolü..."
if command -v grub-file &> /dev/null; then
    grub-file --is-x86-multiboot kernel.bin && echo "Multiboot: OK" || echo "Multiboot: UYARI"
else
    echo "grub-file yok, atlanıyor..."
fi

# ISO oluştur (Önce /tmp'ye, sonra proje dizinine kopyala - WSL permission sorunu için)
echo "=== ISO Oluşturuluyor ==="
rm -rf iso
mkdir -p iso/boot/grub
cp kernel.bin iso/boot/
cp grub/grub.cfg iso/boot/grub/

if command -v grub-mkrescue &> /dev/null; then
    grub-mkrescue -o /tmp/minikernel.iso iso/
    cp /tmp/minikernel.iso ./minikernel.iso
    rm -f /tmp/minikernel.iso
    echo "Başarılı: minikernel.iso oluşturuldu"
else
    echo "HATA: grub-mkrescue bulunamadı. Kurun:"
    echo "  sudo apt install grub-pc-bin xorriso"
    exit 1
fi

echo ""
echo "=== Derleme Tamamlandı ==="
echo "Çalıştırmak için: qemu-system-i386 -cdrom minikernel.iso"