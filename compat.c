#include <chosenos/types.h>

static int cursor = 0;
static u16 screen[80 * 25];

static void render(void) {
    u16* vga = (u16*)0xB8000;

    for (int i = 0; i < 80 * 25; i++) {
        vga[i] = screen[i];
    }
}

static void scroll(void) {
    for (int y = 1; y < 25; y++) {
        for (int x = 0; x < 80; x++) {
            screen[(y - 1) * 80 + x] = screen[y * 80 + x];
        }
    }

    for (int x = 0; x < 80; x++) {
        screen[24 * 80 + x] = 0x0720;
    }

    cursor = 24 * 80;
}

void terminal_clear(void) {
    for (int i = 0; i < 80 * 25; i++) {
        screen[i] = 0x0720;
    }

    cursor = 0;
    render();
}

void terminal_putchar(char c) {
    if (c == '\n') {
        cursor += 80 - (cursor % 80);
        if (cursor >= 80 * 25) scroll();
        render();
        return;
    }

    if (c == '\b') {
        if (cursor > 0) {
            cursor--;
            screen[cursor] = 0x0720;
        }

        render();
        return;
    }

    if (cursor >= 80 * 25) {
        scroll();
    }

    screen[cursor++] = ((u16)0x0F << 8) | c;
    render();
}

void terminal_write(const char* s) {
    while (*s) {
        terminal_putchar(*s++);
    }
}

void terminal_write_hex(u32 value) {
    char hex[] = "0123456789ABCDEF";

    terminal_write("0x");

    for (int i = 28; i >= 0; i -= 4) {
        terminal_putchar(hex[(value >> i) & 0xF]);
    }
}

void desktop_init(void) {
    terminal_clear();
    terminal_write("ChosenOS'a Hosgeldiniz!\n\n");
}