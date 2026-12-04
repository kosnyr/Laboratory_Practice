#include "stm32f4xx.h"

void init_mem(void);
void init_macros(void);
void init_cmsis(void);

#define REG32(A) (*(volatile uint32_t *)(A))
#define MY_AIN   REG32(0x40020010UL)
#define MY_BIN   REG32(0x40020410UL)
#define MY_BSRR  REG32(0x40020418UL)

int main(void)
{
    const uint32_t method = 1; // 1 - память, 2 - макросы, 3 - CMSIS
    const uint32_t led[] = {1UL, 128UL, 16384UL}; // PB0, PB7, PB14
    uint32_t mode = 0, previous = 0;

    if (method == 1) init_mem();
    else if (method == 2) init_macros();
    else init_cmsis();

    while (1) {
        uint32_t a, b, pins = 0;
        if (method == 1) {
            a = *(volatile uint32_t *)0x40020010UL;
            b = *(volatile uint32_t *)0x40020410UL;
        } else if (method == 2) {
            a = MY_AIN;
            b = MY_BIN;
        } else {
            a = READ_REG(GPIOA->IDR);
            b = READ_REG(GPIOB->IDR);
        }

        // К1=D22/PB5, К2=D23/PB3, К3=D24/PA4, К4=D25/PB4
        uint32_t keys[] = {b & (1UL << 5), b & (1UL << 3), a & (1UL << 4)};
        uint32_t pressed = b & (1UL << 4);
        if (pressed && !previous) mode = (mode + 1) % 3;
        previous = pressed;
        for (uint32_t i = 0; i < 3; ++i)
            if (keys[i]) pins |= led[(i + 3 - mode) % 3];

        if (method == 1)
            *(volatile uint32_t *)0x40020418UL = pins | ((~pins & 0x4081UL) << 16);
        else if (method == 2)
            MY_BSRR = pins | ((~pins & 0x4081UL) << 16);
        else
            WRITE_REG(GPIOB->BSRR, pins | ((~pins & 0x4081UL) << 16));
    }
}
