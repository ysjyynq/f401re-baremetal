#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

void Button_Init(void);
uint8_t Button_Read(void); // 1 when pressed, 0 when released.

#endif
