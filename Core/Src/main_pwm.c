#include "stm32f4xx.h"

void pwm_gpio_init(void);

void delay(volatile uint32_t time)
{
    while (time--) {
        __NOP();
    }
}

int main(void)
{
    // Пять уровней: чем меньше период, тем выше частота.
    // Значения — число итераций delay(), а не микросекунды.
    const uint32_t periods[] = {800000, 400000, 200000, 100000, 50000};
    uint32_t count = 0, speed = 0, previous = 0;
    pwm_gpio_init();

    while (1) {
        uint32_t a = READ_REG(GPIOA->IDR), b = READ_REG(GPIOB->IDR);
        uint32_t keys = ((b >> 5) & 1UL) | ((b >> 2) & 2UL) |
                        ((a >> 2) & 4UL) | ((b >> 1) & 8UL);
        uint32_t pressed = keys & ~previous;
        previous = keys;

        if ((pressed & 1UL) && count < 6) ++count; // К1: добавить LED.
        if ((pressed & 2UL) && count > 0) --count; // К2: убрать LED.
        if ((pressed & 4UL) && speed < 4) ++speed; // К3: чаще.
        if ((pressed & 8UL) && speed > 0) --speed; // К4: реже.

        uint32_t T = periods[speed];
        uint32_t bright = T / 2; // Половину периода включены, половину выключены.
        uint32_t mask = ((1UL << count) - 1UL) << 6; // Первые count LED.

        if (bright > 0) {
            SET_BIT(GPIOC->BSRR, mask);
            delay(bright);
        }
        if (bright < T) {
            SET_BIT(GPIOC->BSRR, 0xFC0UL << 16); // Выключить все шесть LED.
            delay(T - bright);
        }
    }
}
