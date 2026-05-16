#pragma once
#include <chosenos/types.h>

void gdt_install(void);
void idt_install(void);
void pic_remap(void);
void panic(const char* reason);
