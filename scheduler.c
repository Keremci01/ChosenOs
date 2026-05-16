#include <chosenos/io.h>
#include <chosenos/types.h>

static volatile u64 ticks = 0;

void scheduler_tick(void) {
    ticks++;
    outb(0x20, 0x20);
}

u64 scheduler_ticks(void) {
    return ticks;
}
