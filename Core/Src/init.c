#include "stm32f4xx.h"

#define REG32(A) (*(volatile uint32_t *)(A))
#define MY_RCC   REG32(0x40023830UL)
#define MY_AMODE REG32(0x40020000UL)
#define MY_APULL REG32(0x4002000CUL)
#define MY_BMODE REG32(0x40020400UL)
#define MY_BTYPE REG32(0x40020404UL)
#define MY_BPULL REG32(0x4002040CUL)
#define MY_BSRR  REG32(0x40020418UL)
#define MY_SET(R, M) ((R) |= (M)) 
#define MY_CLEAR(R, M) ((R) &= ~(M))
#define MY_MODIFY(R, M, V) ((R) = ((R) & ~(M)) | (V))

// Прямой доступ к памяти
void init_mem(void)
{
    volatile uint32_t *a = (volatile uint32_t *)0x40020000UL;
    volatile uint32_t *b = (volatile uint32_t *)0x40020400UL;
    *(volatile uint32_t *)0x40023830UL |= 3UL;
    (void)*(volatile uint32_t *)0x40023830UL;
    b[6] = 0x40810000UL;
    b[0] = (b[0] & ~0x3000CFC3UL) | 0x10004001UL;
    b[1] &= ~0x4081UL;
    b[3] = (b[3] & ~0x3000CFC3UL) | 0xA80UL;
    a[0] &= ~(3UL << 8);
    a[3] = (a[3] & ~(3UL << 8)) | (2UL << 8);
}

// Собственные макросы
void init_macros(void)
{
    MY_SET(MY_RCC, 3UL);
    (void)MY_RCC;
    MY_BSRR = 0x40810000UL;
    MY_MODIFY(MY_BMODE, 0x3000CFC3UL, 0x10004001UL);
    MY_CLEAR(MY_BTYPE, 0x4081UL);
    MY_MODIFY(MY_BPULL, 0x3000CFC3UL, 0xA80UL);
    MY_CLEAR(MY_AMODE, 3UL << 8);
    MY_MODIFY(MY_APULL, 3UL << 8, 2UL << 8);
}

// CMSIS
void init_cmsis(void)
{
    SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN);
    (void)READ_REG(RCC->AHB1ENR);
    WRITE_REG(GPIOB->BSRR, GPIO_BSRR_BR0 | GPIO_BSRR_BR7 | GPIO_BSRR_BR14);
    MODIFY_REG(GPIOB->MODER,
            GPIO_MODER_MODER0 | GPIO_MODER_MODER3 | GPIO_MODER_MODER4 |
            GPIO_MODER_MODER5 | GPIO_MODER_MODER7 | GPIO_MODER_MODER14,
            GPIO_MODER_MODER0_0 | GPIO_MODER_MODER7_0 | GPIO_MODER_MODER14_0);
    CLEAR_BIT(GPIOB->OTYPER, GPIO_OTYPER_OT0 | GPIO_OTYPER_OT7 | GPIO_OTYPER_OT14);
    MODIFY_REG(GPIOB->PUPDR,
               GPIO_PUPDR_PUPD0 | GPIO_PUPDR_PUPD3 | GPIO_PUPDR_PUPD4 |
               GPIO_PUPDR_PUPD5 | GPIO_PUPDR_PUPD7 | GPIO_PUPDR_PUPD14,
               GPIO_PUPDR_PUPD3_1 | GPIO_PUPDR_PUPD4_1 | GPIO_PUPDR_PUPD5_1);
    CLEAR_BIT(GPIOA->MODER, GPIO_MODER_MODER4);
    MODIFY_REG(GPIOA->PUPDR, GPIO_PUPDR_PUPD4, GPIO_PUPDR_PUPD4_1);
}
