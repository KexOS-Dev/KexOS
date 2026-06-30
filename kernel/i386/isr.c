// kernel/i386/isr.c
#include "isr.h"
#include "../lib/vga.h"
#include <stdint.h>
#include <stddef.h>
#define NULL ((void *)0)
void *memcpy(void *dest, const void *src, size_t n) {
    unsigned char *d = (unsigned char *)dest;
    const unsigned char *s = (const unsigned char *)src;
    
    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }
    
    return dest;
}
static isr_handler_t isr_handlers[256];

void isr_default_handler(struct registers_t* regs) {
    vga_setcolor(VGA_COLOR_WHITE, VGA_COLOR_RED);
    vga_puts("\n\n!!! KERNEL PANIC !!!\n");
    vga_puts("Exception: ");
    
    const char* exceptions[] = {
        "Division By Zero", "Debug", "NMI",
        "Breakpoint", "Overflow", "Bound Range",
        "Invalid Opcode", "Device Not Available", "Double Fault",
        "Coprocessor Segment Overrun", "Invalid TSS",
        "Segment Not Present", "Stack Fault", "General Protection",
        "Page Fault", "Reserved", "x87 FP Exception",
        "Alignment Check", "Machine Check", "SIMD FP Exception",
        "Virtualization", "Reserved", "Reserved",
        "Reserved", "Reserved", "Reserved", "Reserved",
        "Reserved", "Reserved", "Reserved", "Reserved", "Reserved"
    };
    
    if (regs->int_no < 32) {
        vga_puts(exceptions[regs->int_no]);
    } else {
        vga_puts("IRQ ");
        char num[4];
        int n = regs->int_no - 32;
        int i = 0;
        if (n == 0) {
            num[i++] = '0';
        } else {
            while (n > 0) {
                num[i++] = '0' + (n % 10);
                n /= 10;
            }
            for (int j = 0; j < i/2; j++) {
                char tmp = num[j];
                num[j] = num[i-1-j];
                num[i-1-j] = tmp;
            }
        }
        num[i] = '\0';
        vga_puts(num);
    }
    
    while(1) {
        __asm__ volatile ("cli; hlt");
    }
}

void isr_handler(struct registers_t* regs) {
    if (isr_handlers[regs->int_no] != NULL) {
        isr_handlers[regs->int_no](regs);
    } else if (regs->int_no < 32) {
        isr_default_handler(regs);
    }
}

void irq_handler(struct registers_t* regs) {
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
