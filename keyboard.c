#include <chosenos/input.h>
#include <chosenos/io.h>
#include <chosenos/shell.h>

static const char keymap[128] = {
    0, 27, '1','2','3','4','5','6','7','8','9','0','-','=', '\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',0,
    'a','s','d','f','g','h','j','k','l',';','\'', '`',0,'\\',
    'z','x','c','v','b','n','m',',','.','/',0,'*',0,' ',0
};

void keyboard_init(void) {
    outb(0x21, inb(0x21) & ~0x02);
}

void keyboard_irq(void) {
    u8 scancode = inb(0x60);
    if (!(scancode & 0x80)) {
        char c = keymap[scancode];
        if (c) shell_input(c);
    }
    outb(0x20, 0x20);
}
