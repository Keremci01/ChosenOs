#include <chosenos/types.h>

void printk(const char*);
void printk_hex(u32);

static u16 io_base = 0;
static int found = 0;

static inline void outl(u16 port, u32 val) {
    __asm__ volatile("outl %0, %1" : : "a"(val), "Nd"(port));
}

static inline u32 inl(u16 port) {
    u32 ret;
    __asm__ volatile("inl %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

void e1000_set_device(u16 bus, u16 slot, u32 bar0) {
    io_base = bar0 & 0xFFFFFFFC;
    found = 1;
}

u32 e1000_read(u32 reg) {
    outl(io_base + 0x00, reg);
    return inl(io_base + 0x04);
}

void e1000_info(void) {
    if (!found) {
        printk("e1000: not found\n");
        return;
    }

    printk("e1000 found\n");
    printk("io=");
    printk_hex(io_base);
    printk("\n");

    u32 ral = e1000_read(0x5400);
    u32 rah = e1000_read(0x5404);

    printk("mac=");
    printk_hex(ral);
    printk(":");
    printk_hex(rah);
    printk("\n");
}