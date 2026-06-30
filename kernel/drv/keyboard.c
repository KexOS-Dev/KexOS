// kernel/drv/keyboard.c
#include "keyboard.h"
#include "../lib/vga.h"
#include "../lib/stddef.h"
#include "../lib/stdint.h"
#include "../lib/keyboard_map.h"

#define KEYBOARD_DATA_PORT    0x60
#define KEYBOARD_STATUS_PORT  0x64

static struct keyboard_buffer_t keyboard_buffer = {0};
static struct keyboard_state_t keyboard_state = {0};
static keyboard_event_callback_t keyboard_callback = NULL;
static int keyboard_initialized = 0;

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "d"(port));
}

static void keyboard_process_scancode(uint8_t scancode) {
    int released = 0;
    
    if (scancode & 0x80) {
        released = 1;
        scancode &= 0x7F;
    }
    
    keyboard_state.released = released;
    keyboard_state.scancode = scancode;
    
    switch (scancode) {
        case 0x2A:
        case 0x36:
            keyboard_state.shift = !released;
            return;
        case 0x1D:
            keyboard_state.ctrl = !released;
            return;
        case 0x38:
            keyboard_state.alt = !released;
            return;
        case 0x3A:
            if (!released) {
                keyboard_state.caps_lock = !keyboard_state.caps_lock;
            }
            return;
        case 0x0E:
            if (!released) {
                size_t next_head = (keyboard_buffer.head + 1) % KEYBOARD_BUFFER_SIZE;
                if (next_head != keyboard_buffer.tail) {
                    keyboard_buffer.buffer[keyboard_buffer.head] = '\b';
                    keyboard_buffer.head = next_head;
                }
            }
            return;
        case 0x1C:
            if (!released) {
                size_t next_head = (keyboard_buffer.head + 1) % KEYBOARD_BUFFER_SIZE;
                if (next_head != keyboard_buffer.tail) {
                    keyboard_buffer.buffer[keyboard_buffer.head] = '\n';
                    keyboard_buffer.head = next_head;
                }
            }
            return;
    }
    
    if (released) {
        return;
    }
    
    char ascii = 0;
    
    if (scancode < 128) {
        if (keyboard_state.shift || keyboard_state.caps_lock) {
            ascii = scancode_to_ascii_shift[scancode];
        } else {
            ascii = scancode_to_ascii[scancode];
        }
    }
    
    keyboard_state.ascii = ascii;
    
    if (ascii && ascii >= 0x20 && ascii <= 0x7E) {
        size_t next_head = (keyboard_buffer.head + 1) % KEYBOARD_BUFFER_SIZE;
        
        if (next_head != keyboard_buffer.tail) {
            keyboard_buffer.buffer[keyboard_buffer.head] = ascii;
            keyboard_buffer.head = next_head;
        }
    }
    
    if (keyboard_callback) {
        keyboard_callback(scancode, ascii, 0);
    }
}

static void keyboard_poll(void) {
    uint8_t status = inb(KEYBOARD_STATUS_PORT);
    
    if (status & 0x01) {
        uint8_t scancode = inb(KEYBOARD_DATA_PORT);
        keyboard_process_scancode(scancode);
    }
}

char keyboard_getchar(void) {
    while (keyboard_buffer.head == keyboard_buffer.tail) {
        keyboard_poll();
        
        for (int i = 0; i < 10000; i++) {
            __asm__ volatile ("nop");
        }
    }
    
    char c = keyboard_buffer.buffer[keyboard_buffer.tail];
    keyboard_buffer.tail = (keyboard_buffer.tail + 1) % KEYBOARD_BUFFER_SIZE;
    
    return c;
}

int keyboard_is_key_pressed(uint8_t scancode) {
    keyboard_poll();
    uint8_t status = inb(KEYBOARD_STATUS_PORT);
    if (!(status & 0x01)) {
        return 0;
    }
    uint8_t data = inb(KEYBOARD_DATA_PORT);
    return data == scancode;
}

void keyboard_register_callback(keyboard_event_callback_t callback) {
    keyboard_callback = callback;
}

void keyboard_init(void) {
    if (keyboard_initialized) return;
    
    keyboard_state.shift = 0;
    keyboard_state.ctrl = 0;
    keyboard_state.alt = 0;
    keyboard_state.caps_lock = 0;
    keyboard_state.num_lock = 1;
    keyboard_state.scroll_lock = 0;
    keyboard_state.released = 0;
    
    keyboard_buffer.head = 0;
    keyboard_buffer.tail = 0;
    
    keyboard_initialized = 1;
}

void keyboard_readline(char* buffer, size_t max_len) {
    size_t i = 0;
    char c;
    
    while (i < max_len - 1) {
        c = keyboard_getchar();
        
        if (c == '\n') {
            buffer[i] = '\0';
            vga_putchar('\n');
            break;
        } else if (c == '\b') {
            if (i > 0) {
                i--;
                vga_putchar('\b');
                vga_putchar(' ');
                vga_putchar('\b');
            }
        } else if (c >= 0x20 && c <= 0x7E) {
            buffer[i++] = c;
            vga_putchar(c);
        }
    }
    
    buffer[i] = '\0';
}
