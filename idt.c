#include <chosenos/types.h>
#include <chosenos/io.h>

void isr_stub_14(void);
void irq_stub_0(void);
void printk(const char* text);
void printk_hex(u32 value);

struct idt_entry {
    u16 base_low;
    u16 selector;
    u8  zero;
    u8  flags;
    u16 base_high;
} __attribute__((packed));

struct idt_ptr {
    u16 limit;
    u32 base;
} __attribute__((packed));

static struct idt_entry idt[256];
static struct idt_ptr idtp;

static void idt_set_gate(u8 num, u32 base, u16 selector, u8 flags) {
    idt[num].base_low = base & 0xFFFF;
    idt[num].base_high = (base >> 16) & 0xFFFF;
    idt[num].selector = selector;
    idt[num].zero = 0;
    idt[num].flags = flags;
}

void pic_remap(void) {
    outb(0x20, 0x11);
    outb(0xA0, 0x11);
    outb(0x21, 0x20);
    outb(0xA1, 0x28);
    outb(0x21, 0x04);
    outb(0xA1, 0x02);
    outb(0x21, 0x01);
    outb(0xA1, 0x01);
    outb(0x21, 0xFE);
    outb(0xA1, 0xFF);
}

void idt_install(void) {
    idtp.limit = sizeof(idt) - 1;
    idtp.base = (u32)&idt;
    idt_set_gate(14, (u32)isr_stub_14, 0x08, 0x8E);
    idt_set_gate(32, (u32)irq_stub_0, 0x08, 0x8E);
    __asm__ volatile("lidt %0" : : "m"(idtp));
}

void page_fault_handler(u32 vector) {
    u32 cr2;
    __asm__ volatile("mov %%cr2, %0" : "=r"(cr2));
    printk("\n[trap] page fault vector=");
    printk_hex(vector);
    printk(" cr2=");
    printk_hex(cr2);
    for (;;) __asm__ volatile("cli; hlt");
}
