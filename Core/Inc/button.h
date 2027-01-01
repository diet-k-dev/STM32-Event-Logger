#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

void Button_Init(void);
void Button_Process(void);
uint32_t Button_GetEventCount(void);

#endif