#include <chosenos/input.h>
#include <chosenos/io.h>

static int mx = 40;
static int my = 12;
static u8 packet[3];
static u8 cycle = 0;

static void mouse_wait_input(void) {
    for (u32 i = 0; i < 100000; i++) if (!(inb(0x64) & 2)) return;
}

static void mouse_wait_output(void) {
    for (u32 i = 0; i < 100000; i++) if (inb(0x64) & 1) return;
}

static void mouse_write(u8 value) {
    mouse_wait_input();
    outb(0x64, 0xD4);
    mouse_wait_input();
    outb(0x60, value);
}

void mouse_init(void) {
    mouse_wait_input();
    outb(0x64, 0xA8);
    mouse_wait_input();
    outb(0x64, 0x20);
    mouse_wait_output();
    u8 status = inb(0x60) | 2;
    mouse_wait_input();
    outb(0x64, 0x60);
    mouse_wait_input();
    outb(0x60, status);
    mouse_write(0xF6);
    mouse_wait_output();
    inb(0x60);
    mouse_write(0xF4);
    mouse_wait_output();
    inb(0x60);
    outb(0x21, inb(0x21) & ~0x04);
    outb(0xA1, inb(0xA1) & ~0x10);
}

void mouse_irq(void) {
    packet[cycle++] = inb(0x60);
    if (cycle == 3) {
        cycle = 0;
        mx += (int)((char)packet[1]);
        my -= (int)((char)packet[2]);
        if (mx < 0) mx = 0;
        if (my < 0) my = 0;
        if (mx > 79) mx = 79;
        if (my > 24) my = 24;
    }
    outb(0xA0, 0x20);
    outb(0x20, 0x20);
}

int mouse_x(void) { return mx; }
int mouse_y(void) { return my; }
