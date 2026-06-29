#include "idt.h"
#include "gdt.h"
#include "../lib/stddef.h"

#define IDT_ENTRIES 256

#define NULL ((void *)0)
static struct idt_entry_t idt_entries[IDT_ENTRIES];
static struct idt_ptr_t idt_ptr;

// Set an IDT gate
void idt_set_gate(uint8_t num, uint32_t base, uint16_t selector, uint8_t flags) {
    idt_entries[num].base_low = base & 0xFFFF;
    idt_entries[num].base_high = (base >> 16) & 0xFFFF;
    idt_entries[num].selector = selector;
    idt_entries[num].zero = 0;
    idt_entries[num].flags = flags;
}

// Initialize IDT
void idt_init(void) {
    // Setup IDT pointer
    idt_ptr.limit = sizeof(idt_entries) - 1;
    idt_ptr.base = (uint32_t)&idt_entries;
    
    // Clear all entries
    for (int i = 0; i < IDT_ENTRIES; i++) {
        idt_set_gate(i, 0, 0, 0);
    }
    
    // Set exception handlers (ISRs 0-31)
    idt_set_gate(0, (uint32_t)isr0, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(1, (uint32_t)isr1, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(2, (uint32_t)isr2, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(3, (uint32_t)isr3, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(4, (uint32_t)isr4, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(5, (uint32_t)isr5, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(6, (uint32_t)isr6, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(7, (uint32_t)isr7, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(8, (uint32_t)isr8, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(9, (uint32_t)isr9, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(10, (uint32_t)isr10, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(11, (uint32_t)isr11, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(12, (uint32_t)isr12, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(13, (uint32_t)isr13, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(14, (uint32_t)isr14, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(15, (uint32_t)isr15, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(16, (uint32_t)isr16, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(17, (uint32_t)isr17, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(18, (uint32_t)isr18, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(19, (uint32_t)isr19, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(20, (uint32_t)isr20, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(21, (uint32_t)isr21, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(22, (uint32_t)isr22, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(23, (uint32_t)isr23, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(24, (uint32_t)isr24, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(25, (uint32_t)isr25, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(26, (uint32_t)isr26, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(27, (uint32_t)isr27, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(28, (uint32_t)isr28, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(29, (uint32_t)isr29, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(30, (uint32_t)isr30, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(31, (uint32_t)isr31, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    
    // Set IRQ handlers (ISRs 32-47)
    idt_set_gate(IRQ0, (uint32_t)irq0, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ1, (uint32_t)irq1, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ2, (uint32_t)irq2, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ3, (uint32_t)irq3, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ4, (uint32_t)irq4, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ5, (uint32_t)irq5, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ6, (uint32_t)irq6, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ7, (uint32_t)irq7, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ8, (uint32_t)irq8, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ9, (uint32_t)irq9, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ10, (uint32_t)irq10, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ11, (uint32_t)irq11, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ12, (uint32_t)irq12, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ13, (uint32_t)irq13, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ14, (uint32_t)irq14, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    idt_set_gate(IRQ15, (uint32_t)irq15, GDT_SELECTOR_KERNEL_CODE, 
                 IDT_FLAG_PRESENT | IDT_FLAG_GATE_INTERRUPT32);
    
    // Load IDT
    __asm__ volatile ("lidt %0" : : "m"(idt_ptr));
}

// Enable IRQs
void idt_enable_irq(void) {
    __asm__ volatile ("sti");
}

// Disable IRQs
void idt_disable_irq(void) {
    __asm__ volatile ("cli");
}
