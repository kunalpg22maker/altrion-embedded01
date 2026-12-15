#include <stdint.h>

#define REG32(addr)  (*(volatile uint32_t *)(addr))

/* RCC */
#define RCC_APB2ENR  REG32(0x40021018)
#define IOPAEN       (1u << 2)     /* GPIOA clock */
#define IOPCEN       (1u << 4)     /* GPIOC clock */

/* GPIOA (button on PA0) */
#define GPIOA_CRL    REG32(0x40010800)
#define GPIOA_IDR    REG32(0x40010808)
#define GPIOA_ODR    REG32(0x4001080C)

/* GPIOC (LED on PC13) */
#define GPIOC_CRH    REG32(0x40011004)
#define GPIOC_ODR    REG32(0x4001100C)

/* SysTick */
#define SYST_CSR     REG32(0xE000E010)
#define SYST_RVR     REG32(0xE000E014)
#define SYST_CVR     REG32(0xE000E018)

void systick_init(void)
{
    SYST_RVR = 71999;                   /* 72 MHz / 1000 - 1 = 1 ms */
    SYST_CVR = 0;
    SYST_CSR = (1u << 0) | (1u << 2);   /* ENABLE | CLKSOURCE */
}

void delay_ms(uint32_t ms)
{
    while (ms--) {
        while (!(SYST_CSR & (1u << 16))) { }   /* wait for COUNTFLAG */
    }
}

int main(void)
{
    /* 1. Clocks for port A and port C */
    RCC_APB2ENR |= IOPAEN | IOPCEN;

    /* 2. PC13 = output push-pull 2 MHz (MODE=10, CNF=00) */
    GPIOC_CRH &= ~(0xFu << 20);
    GPIOC_CRH |=  (0x2u << 20);

    /* 3. PA0 = input with pull-up/down (CNF=10, MODE=00 -> 0x8) */
    GPIOA_CRL &= ~(0xFu << 0);
    GPIOA_CRL |=  (0x8u << 0);
    GPIOA_ODR |=  (1u << 0);            /* ODR bit = 1 selects PULL-UP */

    systick_init();

    while (1) {
        if (!(GPIOA_IDR & (1u << 0))) {         /* pressed = 0 */
            GPIOC_ODR &= ~(1u << 13);           /* LED ON, held */
        } else {
            GPIOC_ODR ^= (1u << 13);            /* blink */
            delay_ms(500);
        }
    }
}