#include <stdint.h>

#define REG32(address)      (*(volatile uint32_t *)(address))

#define GPIOA_BASE          0x40020000u
#define RCC_BASE            0x40023800u

#define GPIOA_MODER         REG32(GPIOA_BASE + 0x00u)
#define GPIOA_BSRR          REG32(GPIOA_BASE + 0x18u)
#define RCC_AHB1ENR         REG32(RCC_BASE + 0x30u)

#define RCC_AHB1ENR_GPIOAEN (1u << 0)

#define GPIO_MODER_MASK     3u
#define GPIO_MODER_OUTPUT   1u

#define LED_D2_PIN          6u
#define LED_D3_PIN          7u

static void gpioa_clock_enable(void)
{
    RCC_AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    (void)RCC_AHB1ENR;
}

static void gpioa_set_output(uint32_t pin)
{
    GPIOA_MODER &= ~(GPIO_MODER_MASK << (pin * 2u));
    GPIOA_MODER |= GPIO_MODER_OUTPUT << (pin * 2u);
}

static void gpioa_set_low(uint32_t pin)
{
    GPIOA_BSRR = 1u << (pin + 16u);
}

int main(void)
{
    gpioa_clock_enable();

    gpioa_set_output(LED_D2_PIN);
    gpioa_set_output(LED_D3_PIN);

    gpioa_set_low(LED_D2_PIN);
    gpioa_set_low(LED_D3_PIN);

    while (1)
    {
    }
}
