#pragma once
#include <chosenos/types.h>

void terminal_clear(void);
void terminal_putchar(char c);
void terminal_write(const char* s);
void terminal_write_hex(u32 value);
void terminal_prompt(void);
