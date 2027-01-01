#ifndef LPUART_H
#define LPUART_H

#include <stdint.h>

void LPUART1_Init(void);
void LPUART1_WriteChar(char character);
void LPUART1_WriteString(const char *string);
void LPUART1_WriteUInt32(uint32_t value);
uint8_t LPUART1_TryReadChar(char *character);

#endif