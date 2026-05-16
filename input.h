#pragma once
#include <chosenos/types.h>

void keyboard_init(void);
void keyboard_irq(void);
void mouse_init(void);
void mouse_irq(void);
int mouse_x(void);
int mouse_y(void);
