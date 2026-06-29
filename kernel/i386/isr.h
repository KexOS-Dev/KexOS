#ifndef ISR_H
#define ISR_H

#include <stdint.h>

// Register dump structure for exception handlers
struct registers_t {
    uint32_t ds;
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t int_no, err_code;
    uint32_t eip, cs, eflags, user_esp, user_ss;
};

// ISR handler function pointer type
typedef void (*isr_handler_t)(struct registers_t*);

// Function prototypes
void isr_handler(struct registers_t* regs);
void irq_handler(struct registers_t* regs);
void isr_register_handler(int num, isr_handler_t handler);

// Default exception handlers
void isr_default_handler(struct registers_t* regs);

#endif
