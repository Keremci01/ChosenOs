void printk(const char* text);

void panic(const char* reason) {
    printk("\n[PANIC] ");
    printk(reason);
    for (;;) __asm__ volatile("cli; hlt");
}
