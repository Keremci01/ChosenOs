#include <chosenos/mm.h>

static u32 next_free_page = 0x100000;

void pmm_init(u32 multiboot_magic, u32 multiboot_info) {
    (void)multiboot_magic;
    (void)multiboot_info;
    next_free_page = 0x200000;
}

void* pmm_alloc_page(void) {
    void* page = (void*)next_free_page;
    next_free_page += PAGE_SIZE;
    return page;
}
