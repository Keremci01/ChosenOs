#include <chosenos/mm.h>

static u32 page_directory[1024] __attribute__((aligned(4096)));
static u32 first_page_table[1024] __attribute__((aligned(4096)));

void vmm_map_page(u32 virt, u32 phys, u32 flags) {
    u32 pd_index = virt >> 22;
    u32 pt_index = (virt >> 12) & 0x03FF;
    u32* table = first_page_table;
    page_directory[pd_index] = ((u32)table) | PAGE_PRESENT | PAGE_WRITABLE;
    table[pt_index] = (phys & 0xFFFFF000) | flags;
}

void paging_init(void) {
    for (u32 i = 0; i < 1024; i++) {
        first_page_table[i] = (i * PAGE_SIZE) | PAGE_PRESENT | PAGE_WRITABLE;
    }
    page_directory[0] = ((u32)first_page_table) | PAGE_PRESENT | PAGE_WRITABLE;
    __asm__ volatile("mov %0, %%cr3" : : "r"(page_directory));
    u32 cr0;
    __asm__ volatile("mov %%cr0, %0" : "=r"(cr0));
    cr0 |= 0x80000000;
    __asm__ volatile("mov %0, %%cr0" : : "r"(cr0));
}
