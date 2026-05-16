#include <chosenos/types.h>

void printk(const char*);
void printk_hex(u32);
void e1000_set_device(u16 bus, u16 slot, u32 bar0);

static inline void outl(u16 port, u32 val) {
    __asm__ volatile("outl %0, %1" : : "a"(val), "Nd"(port));
}

static inline u32 inl(u16 port) {
    u32 ret;
    __asm__ volatile("inl %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static u32 pci_read(u8 bus, u8 slot, u8 func, u8 offset) {
    u32 address = (1 << 31)
        | ((u32)bus << 16)
        | ((u32)slot << 11)
        | ((u32)func << 8)
        | (offset & 0xFC);

    outl(0xCF8, address);
    return inl(0xCFC);
}

void pci_scan(void) {
    printk("pci scan...\n");

    for (u16 bus = 0; bus < 256; bus++) {
        for (u16 slot = 0; slot < 32; slot++) {
            u32 id = pci_read(bus, slot, 0, 0);
            u16 vendor = id & 0xFFFF;

            if (vendor == 0xFFFF) continue;

            u16 device = (id >> 16) & 0xFFFF;

            printk("device found: vendor=");
            printk_hex(vendor);
            printk(" device=");
            printk_hex(device);
            printk("\n");

            if (vendor == 0x8086 && device == 0x100E) {
                u32 bar0 = pci_read(bus, slot, 0, 0x10);
                e1000_set_device(bus, slot, bar0);
                printk("e1000 registered\n");
            }
        }
    }
}