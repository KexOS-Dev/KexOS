#include "irq.h"
#include "idt.h"
#include <stdint.h>
static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "d"(port));
}
static inline unsigned char inb(unsigned short port) {
    unsigned char value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}
// Remap PIC interrupts to IDT entries 32-47
void irq_remap(void) {
    uint8_t mask1 = inb(PIC1_DATA);
    uint8_t mask2 = inb(PIC2_DATA);
    outb(PIC1_COMMAND, PIC_ICW1_INIT | PIC_ICW1_ICW4);
    outb(PIC2_COMMAND, PIC_ICW1_INIT | PIC_ICW1_ICW4);
    outb(PIC1_DATA, 0x20);
    outb(PIC2_DATA, 0x28);
    outb(PIC1_DATA, 0x04);
    outb(PIC2_DATA, 0x02);
    outb(PIC1_DATA, PIC_ICW4_8086);
    outb(PIC2_DATA, PIC_ICW4_8086);
    outb(PIC1_DATA, mask1);
    outb(PIC2_DATA, mask2);
}
// Set (disable) an IRQ mask
void irq_set_mask(uint8_t irq) {
    uint16_t port;
    uint8_t value;
    
    if (irq < 8) {
        port = PIC1_DATA;
    } else {
        port = PIC2_DATA;
        irq -= 8;
    }
    
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    value |= (1 << irq);
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

// Clear (enable) an IRQ mask
void irq_clear_mask(uint8_t irq) {
    uint16_t port;
    uint8_t value;
    
    if (irq < 8) {
        port = PIC1_DATA;
    } else {
        port = PIC2_DATA;
        irq -= 8;
    }
    
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    value &= ~(1 << irq);
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

// Get IRQ mask
uint16_t irq_get_mask(void) {
    uint8_t mask1, mask2;
    
    __asm__ volatile ("inb %1, %0" : "=a"(mask1) : "Nd"(PIC1_DATA));
    __asm__ volatile ("inb %1, %0" : "=a"(mask2) : "Nd"(PIC2_DATA));
    
    return (mask2 << 8) | mask1;
}
