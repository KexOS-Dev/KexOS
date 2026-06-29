#include "gdt.h"
#include <stddef.h>
static struct gdt_entry_t gdt_entries[6];
static struct gdt_ptr_t gdt_ptr;
static struct tss_entry_t tss_entry;
void gdt_set_gate(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) {
    gdt_entries[num].base_low = (base & 0xFFFF);
    gdt_entries[num].base_middle = (base >> 16) & 0xFF;
    gdt_entries[num].base_high = (base >> 24) & 0xFF;

    gdt_entries[num].limit_low = (limit & 0xFFFF);
    gdt_entries[num].granularity = ((limit >> 16) & 0x0F) | (gran & 0xF0);

    gdt_entries[num].access = access;
}
void gdt_set_tss(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) {
    gdt_entries[num].base_low = (base & 0xFFFF);
    gdt_entries[num].base_middle = (base >> 16) & 0xFF;
    gdt_entries[num].base_high = (base >> 24) & 0xFF;
    gdt_entries[num].limit_low = (limit & 0xFFFF);
    gdt_entries[num].granularity = ((limit >> 16) & 0x0F) | (gran & 0xF0);
    gdt_entries[num].access = access;
}
void tss_init(void) {
    uint32_t tss_base = (uint32_t)&tss_entry;
    uint32_t tss_limit = sizeof(tss_entry) - 1;
    for(unsigned int i = 0; i < sizeof(tss_entry); i++) {
        ((uint8_t*)&tss_entry)[i] = 0;
    }
    tss_entry.ss0 = GDT_KERNEL_DATA_SEL;
    tss_entry.esp0 = 0x00000000;
    tss_entry.iomap_base = sizeof(tss_entry);
    gdt_set_tss(5, tss_base, tss_limit, 0x89, 0x40);
}
void gdt_init(void) {
    // Setup GDT pointer
    gdt_ptr.limit = sizeof(gdt_entries) - 1;
    gdt_ptr.base = (uint32_t)&gdt_entries;
    gdt_set_gate(0, 0, 0, 0, 0);
    gdt_set_gate(1, 0, 0xFFFFFFFF,
                 0x9A, // Present, DPL 0, Code, Readable
                 0xCF); // 4K granularity, 32-bit, limit 0xFFFFF
    gdt_set_gate(2, 0, 0xFFFFFFFF,
                 0x92, // Present, DPL 0, Data, Writable
                 0xCF);
    gdt_set_gate(3, 0, 0xFFFFFFFF,
                 0xFA, // Present, DPL 3, Code, Readable
                 0xCF);
    gdt_set_gate(4, 0, 0xFFFFFFFF,
                 0xF2, // Present, DPL 3, Data, Writable
                 0xCF);
    tss_init();
    __asm__ volatile ("lgdt %0" : : "m"(gdt_ptr));
    __asm__ volatile (
        "pushl $0x08\n"          // Kernel code selector (0x08)
        "pushl $1f\n"            // Return address
        "lret\n"                 // Far return
        "1:\n"
        "mov $0x10, %%ax\n"      // Kernel data selector (0x10)
        "mov %%ax, %%ds\n"
        "mov %%ax, %%es\n"
        "mov %%ax, %%fs\n"
        "mov %%ax, %%gs\n"
        "mov %%ax, %%ss\n"
        : : : "eax", "memory"
    );
    __asm__ volatile ("ltr %0" : : "r"((uint16_t)GDT_TSS_SEL));
}
void tss_set_kernel_stack(uint32_t stack) {
    tss_entry.esp0 = stack;
}
