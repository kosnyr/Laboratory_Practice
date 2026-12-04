#include "stm32f4xx.h"

void pwm_gpio_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN |
                     RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_GPIOCEN;
    (void)READ_REG(RCC->AHB1ENR);

    // Шесть внешних светодиодов: PC6-PC11, выходы Push-Pull.
    WRITE_REG(GPIOC->BSRR, 0xFC0UL << 16);
    MODIFY_REG(GPIOC->MODER, 0xFFF000UL, 0x555000UL);
    CLEAR_BIT(GPIOC->OTYPER, 0xFC0UL);
    CLEAR_BIT(GPIOC->OSPEEDR, 0xFFF000UL);
    CLEAR_BIT(GPIOC->PUPDR, 0xFFF000UL);

    // К1=D22/PB5, К2=D23/PB3, К3=D24/PA4, К4=D25/PB4.
    // Кнопки замыкаются на 3,3 В. Внутренняя подтяжка к земле.
    CLEAR_BIT(GPIOA->MODER, 3UL << 8);
    MODIFY_REG(GPIOA->PUPDR, 3UL << 8, 2UL << 8);
    CLEAR_BIT(GPIOB->MODER, (3UL << 6) | (3UL << 8) | (3UL << 10));
    MODIFY_REG(GPIOB->PUPDR,
               (3UL << 6) | (3UL << 8) | (3UL << 10),
               (2UL << 6) | (2UL << 8) | (2UL << 10));
}
