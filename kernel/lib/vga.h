#ifndef VGA_H
#define VGA_H
#include <stdint.h>
#define VGA_COLOR_BLACK         0
#define VGA_COLOR_BLUE          1
#define VGA_COLOR_GREEN         2
#define VGA_COLOR_CYAN          3
#define VGA_COLOR_RED           4
#define VGA_COLOR_MAGENTA       5
#define VGA_COLOR_BROWN         6
#define VGA_COLOR_LIGHT_GREY    7
#define VGA_COLOR_DARK_GREY     8
#define VGA_COLOR_LIGHT_BLUE    9
#define VGA_COLOR_LIGHT_GREEN   10
#define VGA_COLOR_LIGHT_CYAN    11
#define VGA_COLOR_LIGHT_RED     12
#define VGA_COLOR_LIGHT_MAGENTA 13
#define VGA_COLOR_LIGHT_BROWN   14
#define VGA_COLOR_WHITE         15
#define VGA_WIDTH  80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000
void vga_init(void);
void vga_clear(uint8_t color);
void vga_putchar(char c);
void vga_puts(const char* str);
void vga_gotoxy(uint8_t x, uint8_t y);
void vga_getxy(uint8_t* x, uint8_t* y);
void vga_setcolor(uint8_t foreground, uint8_t background);
void vga_putchar_at(char c, uint8_t x, uint8_t y, uint8_t color);
void vga_puts_at(const char* str, uint8_t x, uint8_t y, uint8_t color);
void vga_scroll(void);
static inline uint8_t vga_make_color(uint8_t fg, uint8_t bg) {
    return (bg << 4) | fg;
}
#endif /* VGA_H */
