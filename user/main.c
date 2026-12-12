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

#define LED_PIN             6u
#define LED_MODER_SHIFT     (LED_PIN * 2u)
#define LED_SET_HIGH        (1u << LED_PIN)
#define LED_SET_LOW         (1u << (LED_PIN + 16u))

#define BLINK_DELAY_COUNT   1000000u

static void busy_delay(uint32_t count)
{
    while (count--)
    {
        __asm volatile("nop");
    }
}

static void gpioa_clock_enable(void)
{
    RCC_AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    (void)RCC_AHB1ENR;
}

static void led_init(void)
{
    gpioa_clock_enable();
    GPIOA_MODER &= ~(GPIO_MODER_MASK << LED_MODER_SHIFT);
    GPIOA_MODER |= GPIO_MODER_OUTPUT << LED_MODER_SHIFT;
}

static void led_on(void)
{
    GPIOA_BSRR = LED_SET_LOW;
}

static void led_off(void)
{
    GPIOA_BSRR = LED_SET_HIGH;
}

int main(void)
{
    led_init();

    while (1)
    {
        led_on();
        busy_delay(BLINK_DELAY_COUNT);
        led_off();
        busy_delay(BLINK_DELAY_COUNT);
    }
}
