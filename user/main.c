#include <stdint.h>

typedef struct
{
    volatile uint32_t cr;
    volatile uint32_t pllcfgr;
    volatile uint32_t cfgr;
} rcc_t;

typedef struct
{
    volatile uint32_t acr;
    volatile uint32_t keyr;
    volatile uint32_t optkeyr;
    volatile uint32_t sr;
    volatile uint32_t cr;
    volatile uint32_t optcr;
} flash_t;

#define RCC       ((rcc_t *)0x40023800u)
#define FLASH_REG ((flash_t *)0x40023C00u)

int main(void)
{
    RCC->cr |= (1u << 16u);
    while ((RCC->cr & (1u << 17u)) == 0u)
    {
    }

    RCC->pllcfgr &= ~(0x3Fu << 0u);
    RCC->pllcfgr |= 4u << 0u;
    RCC->pllcfgr &= ~(0x1FFu << 6u);
    RCC->pllcfgr |= 168u << 6u;
    RCC->pllcfgr &= ~(0x3u << 16u);
    RCC->pllcfgr |= 7u << 24u;
    RCC->pllcfgr |= 1u << 22u;

    RCC->cr |= (1u << 24u);
    while ((RCC->cr & (1u << 25u)) == 0u)
    {
    }

    FLASH_REG->acr &= ~(0x7u << 0u);
    FLASH_REG->acr |= 5u << 0u;
    while ((FLASH_REG->acr & (0x7u << 0u)) != (5u << 0u))
    {
    }

    RCC->cfgr &= ~(0x3u << 0u);
    RCC->cfgr |= 2u << 0u;
    while ((RCC->cfgr & (1u << 3u)) == 0u)
    {
    }

    while (1)
    {
    }

    return 0;
}
