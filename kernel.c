void kmain(void) {
    volatile char* video = (volatile char*)0xB8000;

    const char* msg = "Merhaba, benim ilk isletim sistemim!";
    for (int i = 0; msg[i] != '\0'; i++) {
        video[i * 2] = msg[i];
        video[i * 2 + 1] = 0x0F;
    }

    while (1) {
        __asm__ volatile ("hlt");
    }
}