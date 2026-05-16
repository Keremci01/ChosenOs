#include <chosenos/terminal.h>

static volatile u16* const VGA = (u16*)0xB8000;
static u8 cursor_x = 0;
static u8 cursor_y = 0;
static u8 color = 0x0A;

static void move_cursor(void) {
    u16 pos = cursor_y * 80 + cursor_x;
    __asm__ volatile("outb %0, %1" : : "a"((u8)0x0F), "Nd"((u16)0x3D4));
    __asm__ volatile("outb %0, %1" : : "a"((u8)(pos & 0xFF)), "Nd"((u16)0x3D5));
    __asm__ volatile("outb %0, %1" : : "a"((u8)0x0E), "Nd"((u16)0x3D4));
    __asm__ volatile("outb %0, %1" : : "a"((u8)((pos >> 8) & 0xFF)), "Nd"((u16)0x3D5));
}

static void scroll(void) {
    if (cursor_y < 25) return;
    for (u32 y = 1; y < 25; y++) {
        for (u32 x = 0; x < 80; x++) VGA[(y - 1) * 80 + x] = VGA[y * 80 + x];
    }
    for (u32 x = 0; x < 80; x++) VGA[24 * 80 + x] = (u16)' ' | ((u16)color << 8);
    cursor_y = 24;
}

void terminal_clear(void) {
    for (u32 i = 0; i < 80 * 25; i++) VGA[i] = (u16)' ' | ((u16)color << 8);
    cursor_x = 0;
    cursor_y = 0;
    move_cursor();
}

void terminal_putchar(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
            VGA[cursor_y * 80 + cursor_x] = (u16)' ' | ((u16)color << 8);
        }
    } else {
        VGA[cursor_y * 80 + cursor_x] = (u16)c | ((u16)color << 8);
        cursor_x++;
        if (cursor_x >= 80) {
            cursor_x = 0;
            cursor_y++;
        }
    }
    scroll();
    move_cursor();
}

void terminal_write(const char* s) {
    while (*s) terminal_putchar(*s++);
}

void terminal_write_hex(u32 value) {
    const char* hex = "0123456789ABCDEF";
    terminal_write("0x");
    for (int i = 7; i >= 0; --i) terminal_putchar(hex[(value >> (i * 4)) & 0xF]);
}

void terminal_prompt(void) {
    terminal_write("\nchosen:");
    terminal_write("/");
    terminal_write("$ ");
}

void printk(const char* text) { terminal_write(text); }
void printk_hex(u32 value) { terminal_write_hex(value); }
