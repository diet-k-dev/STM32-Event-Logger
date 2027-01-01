#include "stm32g474xx.h"
#include "lpuart.h"

#define LPUART1_KERNEL_CLOCK_HZ  16000000UL
#define LPUART1_BAUD_RATE        115200UL

void LPUART1_Init(void)
{
    /* 1. Enable GPIOA clock */
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;

    /* 2. Ensure HSI16 is enabled */
    RCC->CR |= RCC_CR_HSION;

    while ((RCC->CR & RCC_CR_HSIRDY) == 0U)
    {
    }

    /* 3. Enable LPUART1 clock */
    RCC->APB1ENR2 |= RCC_APB1ENR2_LPUART1EN;

    /* 4. Select HSI16 as LPUART1 clock source */
    RCC->CCIPR &= ~RCC_CCIPR_LPUART1SEL_Msk;
    RCC->CCIPR |= (2UL << RCC_CCIPR_LPUART1SEL_Pos);

    /* 5. Configure PA2 and PA3 as alternate function */
    GPIOA->MODER &=
        ~((3UL << (2U * 2U)) |
          (3UL << (3U * 2U)));

    GPIOA->MODER |=
        ((2UL << (2U * 2U)) |
         (2UL << (3U * 2U)));

    /* Configure push-pull output */
    GPIOA->OTYPER &= ~((1UL << 2U) | (1UL << 3U));

    /* No pull-up or pull-down */
    GPIOA->PUPDR &=
        ~((3UL << (2U * 2U)) |
          (3UL << (3U * 2U)));

    /* 6. Select AF12 for PA2 and PA3 */
    GPIOA->AFR[0] &=
        ~((0xFUL << (2U * 4U)) |
          (0xFUL << (3U * 4U)));

    GPIOA->AFR[0] |=
        ((12UL << (2U * 4U)) |
         (12UL << (3U * 4U)));

    /* 7. Configure LPUART1 */
    LPUART1->CR1 = 0U;
    LPUART1->CR2 = 0U;
    LPUART1->CR3 = 0U;

    /* Prescaler DIV1 */
    LPUART1->PRESC = 0U;

    /* LPUART baud-rate calculation */
    LPUART1->BRR =
        (256UL * LPUART1_KERNEL_CLOCK_HZ
         + (LPUART1_BAUD_RATE / 2UL))
        / LPUART1_BAUD_RATE;

    /* Enable transmitter, receiver and peripheral */
    LPUART1->CR1 =
    USART_CR1_TE |
    USART_CR1_RE |
    USART_CR1_UE;
}

void LPUART1_WriteChar(char character)
{
    /* Wait until transmit data register is empty */
    while ((LPUART1->ISR & USART_ISR_TXE) == 0U)
    {
    }

    LPUART1->TDR = (uint8_t)character;
}

void LPUART1_WriteString(const char *string)
{
    while (*string != '\0')
    {
        LPUART1_WriteChar(*string);
        string++;
    }

    /* Wait until the final character is transmitted */
    while ((LPUART1->ISR & USART_ISR_TC) == 0U)
    {
    }
}

void LPUART1_WriteUInt32(uint32_t value)
{
    char digits[10];
    uint8_t count = 0U;

    if (value == 0U)
    {
        LPUART1_WriteChar('0');
        return;
    }

    while (value > 0U)
    {
        digits[count++] = (char)('0' + (value % 10U));
        value /= 10U;
    }

    while (count > 0U)
    {
        LPUART1_WriteChar(digits[--count]);
    }
}

uint8_t LPUART1_TryReadChar(char *character)
{
    if ((LPUART1->ISR & USART_ISR_RXNE_RXFNE) == 0U)
    {
        return 0U;
    }

    *character = (char)(LPUART1->RDR & 0xFFU);

    return 1U;
}