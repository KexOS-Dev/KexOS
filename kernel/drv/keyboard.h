#ifndef KEYBOARD_H
#define KEYBOARD_H
#include <stdint.h>
#include <stddef.h>
#include "../i386/isr.h"
void keyboard_init(void);
void keyboard_handler(struct registers_t* regs);
char keyboard_getchar(void);
int keyboard_is_key_pressed(uint8_t scancode);
typedef void (*keyboard_event_callback_t)(uint8_t scancode, char ascii, int pressed);
void keyboard_register_callback(keyboard_event_callback_t callback);
#define KEYBOARD_BUFFER_SIZE 256
void keyboard_readline(char* buffer, size_t max_len);
struct keyboard_buffer_t {
    char buffer[KEYBOARD_BUFFER_SIZE];
    volatile size_t head;
    volatile size_t tail;
};
struct keyboard_state_t {
    uint8_t scancode;
    char ascii;
    int shift;
    int ctrl;
    int alt;
    int caps_lock;
    int num_lock;
    int scroll_lock;
    int extended;
    int released;
};

#endif
