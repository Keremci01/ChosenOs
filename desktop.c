#include <chosenos/desktop.h>
#include <chosenos/input.h>
#include <chosenos/types.h>

static volatile u16* const VGA = (u16*)0xB8000;
static int last_x = -1;
static int last_y = -1;
static u16 saved = 0;

static u16 cell(char c, u8 color) {
    return (u16)c | ((u16)color << 8);
}

static void put_at(int x, int y, char c, u8 color) {
    if (x < 0 || y < 0 || x >= 80 || y >= 25) return;
    VGA[y * 80 + x] = cell(c, color);
}

static void write_at(int x, int y, const char* s, u8 color) {
    while (*s) put_at(x++, y, *s++, color);
}

static void fill(int x, int y, int w, int h, char c, u8 color) {
    for (int yy = y; yy < y + h; yy++) {
        for (int xx = x; xx < x + w; xx++) put_at(xx, yy, c, color);
    }
}

static void rect(int x, int y, int w, int h, u8 color) {
    put_at(x, y, '+', color);
    put_at(x + w - 1, y, '+', color);
    put_at(x, y + h - 1, '+', color);
    put_at(x + w - 1, y + h - 1, '+', color);
    for (int i = 1; i < w - 1; i++) {
        put_at(x + i, y, '-', color);
        put_at(x + i, y + h - 1, '-', color);
    }
    for (int i = 1; i < h - 1; i++) {
        put_at(x, y + i, '|', color);
        put_at(x + w - 1, y + i, '|', color);
    }
}

void desktop_init(void) {
    fill(0, 0, 80, 25, ' ', 0x17);
    write_at(2, 1, "ChosenOS", 0x1F);
    write_at(27, 1, "ChosenOS'a Hosgeldiniz!", 0x1E);
    write_at(64, 1, "dev build", 0x1F);
    rect(6, 4, 68, 18, 0x0F);
    write_at(9, 4, " terminal ", 0x0F);
    write_at(9, 6, "ChosenOS shell ready", 0x0A);
    write_at(9, 7, "type 'help' for commands", 0x0A);
    write_at(9, 9, "chosen:/$ ", 0x0F);
    write_at(2, 23, "Fictional RAM disk: /boot /home /dev /sys", 0x1F);
}

void desktop_tick(void) {
    int x = mouse_x();
    int y = mouse_y();
    if (last_x >= 0 && last_y >= 0) VGA[last_y * 80 + last_x] = saved;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x > 79) x = 79;
    if (y > 24) y = 24;
    saved = VGA[y * 80 + x];
    VGA[y * 80 + x] = cell(219, 0xF0);
    last_x = x;
    last_y = y;
}
