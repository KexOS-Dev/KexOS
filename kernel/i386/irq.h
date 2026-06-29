#ifndef IRQ_H
#define IRQ_H

#include <stdint.h>

// PIC ports
#define PIC1_COMMAND 0x20
#define PIC1_DATA    0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA    0xA1

// PIC commands
#define PIC_ICW1_ICW4       0x01
#define PIC_ICW1_SINGLE     0x02
#define PIC_ICW1_INTERVAL4  0x04
#define PIC_ICW1_LEVEL      0x08
#define PIC_ICW1_INIT       0x10

#define PIC_ICW4_8086       0x01
#define PIC_ICW4_AUTO       0x02
#define PIC_ICW4_BUF_SLAVE  0x08
#define PIC_ICW4_BUF_MASTER 0x0C
#define PIC_ICW4_SFNM       0x10

// Function prototypes
void irq_remap(void);
void irq_set_mask(uint8_t irq);
void irq_clear_mask(uint8_t irq);
uint16_t irq_get_mask(void);

#endif
