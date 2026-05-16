#include <chosenos/cpu.h>
#include <chosenos/mm.h>
#include <chosenos/types.h>

void printk(const char* text);
void printk_hex(u32 value);

void kernel_main(u32 magic, u32 multiboot_info) {
    printk("[boot] ChosenOS kernel entered\n");
    printk("[boot] multiboot magic=");
    printk_hex(magic);
    printk("\n");

    gdt_install();
    printk("[cpu ] gdt loaded\n");

    pic_remap();
    idt_install();
    printk("[cpu ] idt loaded\n");

    pmm_init(magic, multiboot_info);
    printk("[mm  ] physical memory manager online\n");

    paging_init();
    printk("[mm  ] paging enabled\n");

    __asm__ volatile("sti");
    printk("[sched] timer irq enabled\n");
    printk("[ChosenOS] kernel initialized\n");

    for (;;) __asm__ volatile("hlt");
}
