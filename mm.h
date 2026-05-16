#pragma once
#include <chosenos/types.h>

#define PAGE_SIZE 4096
#define PAGE_PRESENT 0x001
#define PAGE_WRITABLE 0x002
#define PAGE_USER 0x004

void pmm_init(u32 multiboot_magic, u32 multiboot_info);
void* pmm_alloc_page(void);
void paging_init(void);
void vmm_map_page(u32 virt, u32 phys, u32 flags);
