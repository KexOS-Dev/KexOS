#include <lib/multiboot.h>
#include <lib/vga.h>
#include <i386/gdt.h>
#include <i386/idt.h>
#include <i386/irq.h>
#include <i386/isr.h>

__attribute__((section(".multiboot")))
struct multiboot_header_t mboot_header = {
    .magic = MULTIBOOT_MAGIC,
    .flags = MULTIBOOT_FLAGS,
    .checksum = -(MULTIBOOT_MAGIC + MULTIBOOT_FLAGS)
};

void _main(struct multiboot_info_t *mboot_info, uint32_t mboot_magic) {
    // Initialize VGA
    vga_init();
    vga_puts("Initializing GDT...\n");
    
    // Initialize GDT
    gdt_init();
    vga_puts("GDT initialized.\n");
    
    // Initialize IDT
    vga_puts("Initializing IDT...\n");
    idt_init();
    vga_puts("IDT initialized.\n");
    
    // Remap PIC
    vga_puts("Remapping PIC...\n");
    irq_remap();
    vga_puts("PIC remapped.\n");
    vga_puts("\nSystem ready!\n");
    
    // Main loop
    while(1) {
        __asm__ volatile ("hlt");
    }
}
