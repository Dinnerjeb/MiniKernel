#include "shell.h"
#include "vga.h"
#include "keyboard.h"
#include "mem.h"

/* Komut karşılaştırma */
static int shell_strcmp(const char* a, const char* b) {
    while (*a && (*a == *b)) {
        a++;
        b++;
    }
    return *(unsigned char*)a - *(unsigned char*)b;
}

/* Komutları string olarak yazdır */
static void shell_cmd_help(void) {
    vga_writestring("Commands:\n");
    vga_writestring("  help        show this list\n");
    vga_writestring("  clear       clear the screen\n");
    vga_writestring("  echo <text> print text to the screen\n");
    vga_writestring("  mem         memory info\n");
    vga_writestring("  color <0-F> change text color (hex)\n");
    vga_writestring("  about       about the kernel (pangolin!)\n");
    vga_writestring("  reboot      restart\n");
    vga_writestring("  halt        stop\n");
}

static void shell_cmd_clear(void) {
    vga_clear();
}

static void shell_cmd_echo(const char* args) {
    if (args && *args) {
        vga_writestring(args);
        vga_putchar('\n');
    }
}

static void shell_cmd_mem(void) {
    mem_show();
}

static void shell_cmd_color(const char* args) {
    if (args && *args) {
        unsigned char color = 0;
        if (args[0] >= '0' && args[0] <= '9') {
            color = args[0] - '0';
        } else if (args[0] >= 'A' && args[0] <= 'F') {
            color = args[0] - 'A' + 10;
        } else if (args[0] >= 'a' && args[0] <= 'f') {
            color = args[0] - 'a' + 10;
        }
        vga_setcolor(vga_entry_color(color, VGA_COLOR_BLACK));
        vga_writestring("Color changed.\n");
    } else {
        vga_writestring("Usage: color <0-F>\n");
    }
}

static void shell_cmd_about(void) {
    vga_writestring("          _.--~~~~--._\n");
    vga_writestring("       .-'  /\\/\\/\\/\\ '-.'\n");
    vga_writestring("     .'  /\\/\\/\\/\\/\\/\\/\\  `.'\n");
    vga_writestring("  .-'  /\\/\\/\\/\\/\\/\\/\\/\\/\\  `-._\n");
    vga_writestring(" / o\\ /\\/\\/\\/\\/\\/\\/\\/\\/\\/\\   `-.__'\n");
    vga_writestring(" \\_ ,'\\/\\/\\/\\/\\/\\/\\/\\/\\/\\/\\_    `~-.'\n");
    vga_writestring("   `-. /\\/\\/\\/\\/\\/\\/\\/\\/\\/\\/ `~-.__ `.'\n");
    vga_writestring("     |\\_`-.______________.-'  `~-.__.''\n");
    vga_writestring("    /_/ \\_\\      /_/  \\_\\\n");
    vga_writestring("MiniKernel 0.1\n");
    vga_writestring("OS:      x86 (32-bit)\n");
    vga_writestring("Arch:    GRUB / Multiboot\n");
    vga_writestring("Boot:    VGA text 80x25\n");
    vga_writestring("Memory:  built-in (educational)\n");
    vga_writestring("Display: pangolin!\n");
}

static void shell_cmd_reboot(void) {
    vga_writestring("Rebooting...\n");
    /* Keyboard controller üzerinden reset */
    __asm__ volatile (
        "cli\n"
        "mov $0xFE, %al\n"
        "out %al, $0x64\n"
        "hlt\n"
    );
}

static void shell_cmd_halt(void) {
    vga_writestring("System halted. You can close the virtual machine.\n");
    __asm__ volatile ("cli; hlt");
}

/* Komutu işle */
void shell_process_command(const char* cmd) {
    /* Komut ve argümanı ayır */
    char command[32] = {0};
    char args[96] = {0};
    int i = 0;

    /* Komut kısmını al */
    while (cmd[i] && cmd[i] != ' ' && cmd[i] != '\t' && i < 31) {
        command[i] = cmd[i];
        i++;
    }
    command[i] = '\0';

    /* Argüman kısmını atla (boşlukları geç) */
    while (cmd[i] == ' ' || cmd[i] == '\t') {
        i++;
    }

    /* Argümanı kopyala */
    int j = 0;
    while (cmd[i] && j < 95) {
        args[j++] = cmd[i++];
    }
    args[j] = '\0';

    /* Komutu çalıştır */
    if (shell_strcmp(command, "help") == 0) {
        shell_cmd_help();
    } else if (shell_strcmp(command, "clear") == 0) {
        shell_cmd_clear();
    } else if (shell_strcmp(command, "echo") == 0) {
        shell_cmd_echo(args);
    } else if (shell_strcmp(command, "mem") == 0) {
        shell_cmd_mem();
    } else if (shell_strcmp(command, "color") == 0) {
        shell_cmd_color(args);
    } else if (shell_strcmp(command, "about") == 0) {
        shell_cmd_about();
    } else if (shell_strcmp(command, "reboot") == 0) {
        shell_cmd_reboot();
    } else if (shell_strcmp(command, "halt") == 0) {
        shell_cmd_halt();
    } else if (command[0] != '\0') {
        vga_writestring("Unknown command: ");
        vga_writestring(command);
        vga_writestring("\n(type 'help')\n");
    }
}

/* Shell döngüsü */
void shell_run(void) {
    char buffer[SHELL_BUFFER_SIZE];
    int pos = 0;

    shell_print_prompt();

    while (1) {
        char c = keyboard_getchar();

        if (c == 0) {
            continue;
        }

        if (c == '\n' || c == '\r') {
            /* Enter - komutu işle */
            vga_putchar('\n');
            buffer[pos] = '\0';
            shell_process_command(buffer);
            pos = 0;
            shell_print_prompt();
        } else if (c == '\b' || c == 0x7F) {
            /* Backspace */
            if (pos > 0) {
                pos--;
                vga_putchar('\b');
                vga_putchar(' ');
                vga_putchar('\b');
            }
        } else if (pos < SHELL_BUFFER_SIZE - 1) {
            /* Normal karakter */
            buffer[pos++] = c;
            vga_putchar(c);
        }

        /* CPU'yu dinlendir (busy loop önlemi) */
        __asm__ volatile ("hlt");
    }
}

void shell_print_prompt(void) {
    vga_writestring("user@minikernel> ");
}

void shell_init(void) {
    keyboard_init();
}