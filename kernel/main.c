// kernel/main.c
#include <lib/multiboot.h>
#include <lib/vga.h>
#include <i386/gdt.h>
#include <i386/idt.h>
#include <i386/irq.h>
#include <i386/isr.h>
#include <keyboard.h>
#include <mm/pmm.h>

__attribute__((section(".multiboot")))
struct multiboot_header_t mboot_header = {
    .magic = MULTIBOOT_MAGIC,
    .flags = MULTIBOOT_FLAGS,
    .checksum = -(MULTIBOOT_MAGIC + MULTIBOOT_FLAGS)
};

void _main(struct multiboot_info_t *mboot_info, uint32_t mboot_magic) {
    vga_init();
    vga_puts("KexOS v0.1\n");
    
    vga_puts("Initializing GDT...\n");
    gdt_init();
    vga_puts("GDT initialized.\n");
    
    vga_puts("Initializing IDT...\n");
    idt_init();
    vga_puts("IDT initialized.\n");
    
    vga_puts("Remapping PIC...\n");
    irq_remap();
    vga_puts("PIC remapped.\n");
    
    vga_puts("Initializing Physical Memory Manager...\n");
    pmm_init_from_multiboot(mboot_info);
    pmm_print_info();
    vga_puts("PMM initialized.\n");
    
    vga_puts("Initializing keyboard...\n");
    keyboard_init();
    vga_puts("Keyboard initialized.\n");
    
    vga_puts("\nSystem ready!\n");
    vga_puts("Type commands or press keys.\n\n");
     __asm__ volatile("sti");
    static char buffer[65536];
    while(1) {
        vga_puts("> ");
        keyboard_readline(buffer, sizeof(buffer));
        vga_puts("\n");
        
        if (buffer[0] == '\0') {
            continue;
        }
        
        if (buffer[0] == 'h' && buffer[1] == 'e' && buffer[2] == 'l' && buffer[3] == 'p' && buffer[4] == '\0') {
            vga_puts("Commands:\n");
            vga_puts("  help     - Show this help\n");
            vga_puts("  info     - Show system info\n");
            vga_puts("  mem      - Show memory info\n");
            vga_puts("  clear    - Clear screen\n");
            vga_puts("  reboot   - Reboot system\n");
            vga_puts("  halt     - Halt system\n");
        }
        else if (buffer[0] == 'i' && buffer[1] == 'n' && buffer[2] == 'f' && buffer[3] == 'o' && buffer[4] == '\0') {
            vga_puts("KexOS v0.1\n");
            vga_puts("Architecture: i386\n");
            vga_puts("Multiboot compliant: Yes\n");
        }
        else if (buffer[0] == 'm' && buffer[1] == 'e' && buffer[2] == 'm' && buffer[3] == '\0') {
            pmm_print_info();
        }
        else if (buffer[0] == 'c' && buffer[1] == 'l' && buffer[2] == 'e' && buffer[3] == 'a' && buffer[4] == 'r' && buffer[5] == '\0') {
            vga_clear(vga_make_color(VGA_COLOR_WHITE, VGA_COLOR_BLUE));
            vga_gotoxy(0, 0);
        }
        else if (buffer[0] == 'r' && buffer[1] == 'e' && buffer[2] == 'b' && buffer[3] == 'o' && buffer[4] == 'o' && buffer[5] == 't' && buffer[6] == '\0') {
            vga_puts("Rebooting...\n");
            __asm__ volatile ("int $0x19");
        }
        else if (buffer[0] == 'h' && buffer[1] == 'a' && buffer[2] == 'l' && buffer[3] == 't' && buffer[4] == '\0') {
            vga_puts("System halted.\n");
            while(1) {
                __asm__ volatile ("cli; hlt");
            }
        }
        else {
            vga_puts("Unknown command: ");
            vga_puts(buffer);
            vga_puts("\n");
        }
    }
}
