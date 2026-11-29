# MiniKernel

x86-32 mimaride geliştirilmiş, eğitim amaçlı basit bir işletim sistemi çekirdeği.

## Özellikler

- **GRUB Multiboot** ile önyükleme
- **VGA text mode 80x25** ekran çıkışı
- **PS/2 klavye** desteği (polling)
- Kabuk (shell) komutları:
  - `help` - Komut listesini göster
  - `clear` - Ekranı temizle
  - `echo <text>` - Metni ekrana yazdır
  - `mem` - Bellek bilgisi göster
  - `color <0-F>` - Yazı rengini değiştir
  - `about` - Hakkında (pangolin ASCII art)
  - `reboot` - Sistemi yeniden başlat
  - `halt` - Sistemi durdur

## Kurulum (WSL / Linux)

```bash
# Gerekli araçları yükle
sudo apt update
sudo apt install build-essential nasm grub-pc-bin xorriso qemu-system-i386

# (İsteğe bağlı) Cross-compiler için:
# sudo apt install gcc-multilib
```

## Derleme ve Çalıştırma

```bash
# Derleme
chmod +x build.sh
./build.sh

# QEMU ile test et
qemu-system-i386 -cdrom minikernel.iso
```

## Dosya Yapısı

```
boot/
  boot.asm      - Assembly önyükleyici (Multiboot)
  linker.ld     - Linker komut dosyası
kernel/
  kernel.c      - Ana çekirdek giriş noktası
  vga.c/h       - VGA text mode sürücüsü
  shell.c/h     - Komut yorumlayıcısı
  keyboard.c/h  - PS/2 klavye sürücüsü
  mem.c/h       - Bellek bilgisi
grub/
  grub.cfg      - GRUB yapılandırması
build.sh        - Derleme scripti
```

## Notlar

- Bu çekirdek, GitHub'daki `Dinnerjeb/MiniKernel` deposundaki derlenmiş `kernel.bin`'in yeniden yazımıdır.
- Kaynak kodu orijinal ISO'da bulunmamaktadır; bu dosyalar sıfırdan yazılmıştır.
- Çalışmak için i686-elf cross-compiler veya gcc-multilib gereklidir.

## Lisans

Eğitim amaçlıdır.