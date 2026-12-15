# Week 1: Blink from Registers (STM32F103C8 Blue Pill)

Bare-metal C, no HAL or vendor library. All peripherals are controlled by writing
memory-mapped registers directly. Simulated in Wokwi (VS Code + PlatformIO, CMSIS used
only for startup/linker).

## Pins used

| Function | Pin | Direction | Notes |
|---|---|---|---|
| LED | PC13 | Output (push-pull, 2 MHz) | Active-low: 0 = ON |
| Button | PA0 | Input with pull-up | Other side to GND; pressed = 0 |

## Register table

| # | Register | Address | Bit(s) | Value | Why |
|---|---|---|---|---|---|
| 1 | RCC_APB2ENR | 0x40021018 | 2 (IOPAEN) | 1 | Enable GPIOA clock (button) |
| 2 | RCC_APB2ENR | 0x40021018 | 4 (IOPCEN) | 1 | Enable GPIOC clock (LED) |
| 3 | GPIOC_CRH | 0x40011004 | 23:22 (CNF13) | 00 | PC13 general-purpose push-pull |
| 4 | GPIOC_CRH | 0x40011004 | 21:20 (MODE13) | 10 | PC13 output, 2 MHz |
| 5 | GPIOC_ODR | 0x4001100C | 13 | toggled (XOR) / cleared | Blink LED / hold LED on |
| 6 | GPIOA_CRL | 0x40010800 | 3:2 (CNF0) | 10 | PA0 input with pull-up/pull-down |
| 7 | GPIOA_CRL | 0x40010800 | 1:0 (MODE0) | 00 | PA0 input mode |
| 8 | GPIOA_ODR | 0x4001080C | 0 | 1 | Selects pull-UP for PA0 |
| 9 | GPIOA_IDR | 0x40010808 | 0 | read | Button state (0 = pressed) |
| 10 | SYST_RVR | 0xE000E014 | 23:0 | 71999 | Reload value for 1 ms tick |
| 11 | SYST_CVR | 0xE000E018 | 23:0 | 0 | Clear current counter |
| 12 | SYST_CSR | 0xE000E010 | 0 (ENABLE) | 1 | Start SysTick |
| 13 | SYST_CSR | 0xE000E010 | 2 (CLKSOURCE) | 1 | Use processor clock |
| 14 | SYST_CSR | 0xE000E010 | 16 (COUNTFLAG) | read | Set when counter reaches 0 (polled) |

## SysTick timing

LOAD = (clock / 1000) - 1 = (72,000,000 / 1000) - 1 = 71999 -> 1 ms per tick.
`delay_ms(500)` waits for 500 COUNTFLAG events = 500 ms.

SysTick is a 24-bit counter (max 16,777,215), so a single 500 ms count at 72 MHz
(36,000,000 ticks) does not fit. A 1 ms tick repeated 500 times is used instead.

## How I verified the clock

Tried LOAD = 7999 (8 MHz assumption): blink was far too fast.
Changed to LOAD = 71999 (72 MHz): blink slowed to the expected rate.
Counted [ ] LED flips in 10 s of simulator time (expected 20).

## Behaviour

- Button released (PA0 = 1): LED blinks every 500 ms.
- Button held (PA0 = 0): LED stays ON.
- Button is polled, so a press may take up to 500 ms to take effect during a delay.

## Proof

- [ ] Screenshot: Wokwi with PC13 / PA0 pin labels
- [ ] Screenshot or short video: blinking
- [ ] Screenshot: button held, LED on, PA0 = Low

## Files

- `main.c`: bare-metal blink + button code