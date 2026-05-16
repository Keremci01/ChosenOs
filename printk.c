#include <chosenos/types.h>

static volatile u16* const VGA = (u16*)0xB8000;
static u8 cursor_x = 0;
static u8 cursor_y = 0;

static void putc(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
        return;
    }

    VGA[cursor_y * 80 + cursor_x] = (u16)c | ((u16)0x0A << 8);
    cursor_x++;

    if (cursor_x >= 80) {
        cursor_x = 0;
        cursor_y++;
    }
}

void printk(const char* text) {
    while (*text) putc(*text++);
}

void printk_hex(u32 value) {
    const char* hex = "0123456789ABCDEF";
    printk("0x");
    for (int i = 7; i >= 0; --i) putc(hex[(value >> (i * 4)) & 0xF]);
}
