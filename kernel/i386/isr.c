#include "isr.h"
#include "../lib/vga.h"
#include <stdint.h>
#define NULL ((void *)0)
static isr_handler_t isr_handlers[256];
#include "../lib/stddef.h"
void *memcpy(void *dest, const void *src, size_t n) {
    unsigned char *d = (unsigned char*)dest;
    const unsigned char *s = (const unsigned char*)src;
    
    while (n--) {
        *d++ = *s++;
    }
    
    return dest;
}
// Default exception handler
void isr_default_handler(struct registers_t* regs) {
    vga_setcolor(VGA_COLOR_WHITE, VGA_COLOR_RED);
    vga_puts("\n\n!!! KERNEL PANIC !!!\n");
    vga_puts("Unhandled exception: ");
    
    // Print exception name
    const char* exceptions[] = {
        "Division By Zero", "Debug", "Non Maskable Interrupt",
        "Breakpoint", "Overflow", "Bound Range Exceeded",
        "Invalid Opcode", "Device Not Available", "Double Fault",
        "Coprocessor Segment Overrun", "Invalid TSS",
        "Segment Not Present", "Stack Fault", "General Protection Fault",
        "Page Fault", "Reserved", "x87 Floating Point Exception",
        "Alignment Check", "Machine Check", "SIMD Floating Point Exception",
        "Virtualization Exception", "Reserved", "Reserved",
        "Reserved", "Reserved", "Reserved", "Reserved",
        "Reserved", "Reserved", "Reserved", "Reserved", "Reserved"
    };
    
    if (regs->int_no < 32) {
        vga_puts(exceptions[regs->int_no]);
    } else {
        vga_puts("Unknown");
    }
    while(1) {
        __asm__ volatile ("cli; hlt");
    }
}

// ISR handler
void isr_handler(struct registers_t* regs) {
    if (isr_handlers[regs->int_no] != NULL) {
        isr_handlers[regs->int_no](regs);
    } else if (regs->int_no < 32) {
        isr_default_handler(regs);
    }
}

// IRQ handler (stub - to be implemented with PIC)
void irq_handler(struct registers_t* regs) {
    // Send EOI to PIC
    if (regs->int_no >= 40) {
        __asm__ volatile ("outb %0, %1" : : "a"((unsigned char)0x20), "d"((unsigned short)0xA0));
    }

    __asm__ volatile ("outb %0, %1" : : "a"((unsigned char)0x20), "d"((unsigned short)0x20));
    
    if (isr_handlers[regs->int_no] != NULL) {
        isr_handlers[regs->int_no](regs);
    }
}

void isr_register_handler(int num, isr_handler_t handler) {
    isr_handlers[num] = handler;
}
