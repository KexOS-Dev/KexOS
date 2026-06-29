#include "vga.h"

static uint16_t* vga_buffer = (uint16_t*)VGA_MEMORY;
static uint8_t vga_color = 0x07;
static uint8_t cursor_x = 0;
static uint8_t cursor_y = 0;

#define VGA_CRTC_INDEX  0x3D4
#define VGA_CRTC_DATA   0x3D5
#define VGA_CURSOR_HIGH 0x0E
#define VGA_CURSOR_LOW  0x0F

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}
static void vga_update_cursor(void) {
    uint16_t pos = cursor_y * VGA_WIDTH + cursor_x;
    
    outb(VGA_CRTC_INDEX, VGA_CURSOR_HIGH);
    outb(VGA_CRTC_DATA, (pos >> 8) & 0xFF);
    outb(VGA_CRTC_INDEX, VGA_CURSOR_LOW);
    outb(VGA_CRTC_DATA, pos & 0xFF);
}

void vga_init(void) {
    vga_color = vga_make_color(VGA_COLOR_WHITE, VGA_COLOR_BLUE);
    vga_clear(vga_color);
    cursor_x = 0;
    cursor_y = 0;
    vga_update_cursor();
}

void vga_clear(uint8_t color) {
    uint16_t blank = 0x20 | (color << 8);
    int i;
    
    for (i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga_buffer[i] = blank;
    }
    
    cursor_x = 0;
    cursor_y = 0;
    vga_update_cursor();
}

void vga_gotoxy(uint8_t x, uint8_t y) {
    if (x < VGA_WIDTH && y < VGA_HEIGHT) {
        cursor_x = x;
        cursor_y = y;
        vga_update_cursor();
    }
}

void vga_getxy(uint8_t* x, uint8_t* y) {
    if (x) *x = cursor_x;
    if (y) *y = cursor_y;
}

void vga_setcolor(uint8_t foreground, uint8_t background) {
    vga_color = vga_make_color(foreground, background);
}

void vga_scroll(void) {
    int i;
    
    for (i = 0; i < (VGA_HEIGHT - 1) * VGA_WIDTH; i++) {
        vga_buffer[i] = vga_buffer[i + VGA_WIDTH];
    }
    
    uint16_t blank = 0x20 | (vga_color << 8);
    for (i = (VGA_HEIGHT - 1) * VGA_WIDTH; i < VGA_HEIGHT * VGA_WIDTH; i++) {
        vga_buffer[i] = blank;
    }
}

void vga_putchar(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\r') {
        cursor_x = 0;
    } else if (c == '\t') {
        cursor_x = (cursor_x + 4) & ~3;
        if (cursor_x >= VGA_WIDTH) {
            cursor_x = VGA_WIDTH - 1;
        }
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
            vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = 0x20 | (vga_color << 8);
        }
    } else {
        vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = c | (vga_color << 8);
        cursor_x++;
    }
    
    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }
    
    if (cursor_y >= VGA_HEIGHT) {
        vga_scroll();
        cursor_y = VGA_HEIGHT - 1;
    }
    
    vga_update_cursor();
}

void vga_puts(const char* str) {
    while (*str) {
        vga_putchar(*str++);
    }
}

void vga_putchar_at(char c, uint8_t x, uint8_t y, uint8_t color) {
    if (x < VGA_WIDTH && y < VGA_HEIGHT) {
        vga_buffer[y * VGA_WIDTH + x] = c | (color << 8);
    }
}

void vga_puts_at(const char* str, uint8_t x, uint8_t y, uint8_t color) {
    while (*str && x < VGA_WIDTH) {
        vga_putchar_at(*str++, x++, y, color);
    }
}
