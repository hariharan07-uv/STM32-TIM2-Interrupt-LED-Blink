#include <stdint.h>

// Base addresses for STM32F411
#define RCC_BASE        0x40023800UL
#define GPIOD_BASE      0x40020C00UL
#define TIM2_BASE       0x40000000UL
#define NVIC_ISER0      (*(volatile uint32_t *)0xE000E100UL) // Cortex-M4 NVIC Set-Enable Reg 0
#define DBGMCU_CR       (*(volatile uint32_t *)0xE0042004UL) // Debug MCU Configuration Reg

// RCC registers
#define RCC_AHB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x40))

// GPIOD registers (LED on PD12)
#define GPIOD_MODER     (*(volatile uint32_t *)(GPIOD_BASE + 0x00))
#define GPIOD_ODR       (*(volatile uint32_t *)(GPIOD_BASE + 0x14))

// TIM2 registers (32-bit General-Purpose Timer on APB1)
#define TIM2_CR1        (*(volatile uint32_t *)(TIM2_BASE + 0x00)) // Control Register 1
#define TIM2_DIER       (*(volatile uint32_t *)(TIM2_BASE + 0x0C)) // DMA/Interrupt Enable Reg
#define TIM2_SR         (*(volatile uint32_t *)(TIM2_BASE + 0x10)) // Status Register
#define TIM2_EGR        (*(volatile uint32_t *)(TIM2_BASE + 0x14)) // Event Generation Register
#define TIM2_PSC        (*(volatile uint32_t *)(TIM2_BASE + 0x28)) // Prescaler Register
#define TIM2_ARR        (*(volatile uint32_t *)(TIM2_BASE + 0x2C)) // Auto-Reload Register

int main(void) {
    // 1. Enable clocks for GPIOD (AHB1 bit 3) and TIM2 (APB1 bit 0)
    RCC_AHB1ENR |= (1U << 3);
    RCC_APB1ENR |= (1U << 0);

    // 2. Configure PD12 as General Purpose Output (Bits 25:24 = 01)
    GPIOD_MODER &= ~(3U << (12 * 2));
    GPIOD_MODER |=  (1U << (12 * 2));

    // 3. Configure TIM2 Timebase (Default HSI clock = 16 MHz)
    // Prescaler = 16000 - 1 -> Timer tick = 16,000,000 / 16,000 = 1,000 Hz (1 ms per tick)
    TIM2_PSC = 16000U - 1U;

    // Auto-Reload = 500 - 1 -> Overflow/Update event every 500 ticks (500 ms)
    TIM2_ARR = 500U - 1U;

    // Force an update event (UG = Bit 0) to load PSC into shadow register immediately, then clear UIF
    TIM2_EGR = (1U << 0);
    TIM2_SR  = 0U;

    // 4. Enable TIM2 Update Interrupt (UIE = Bit 0 in TIM2_DIER)
    TIM2_DIER |= (1U << 0);

    // 5. Enable TIM2 global interrupt in Cortex-M4 NVIC (IRQ #28 -> Bit 28 in NVIC_ISER0)
    NVIC_ISER0 |= (1U << 28);

    // Keep debug clock active during WFI sleep so ST-LINK stays connected
    DBGMCU_CR |= (1U << 0);

    // 6. Start the timer counter (CEN = Bit 0 in TIM2_CR1)
    TIM2_CR1 |= (1U << 0);

    // 7. Sleep until TIM2 wakes the CPU every 500 ms
    for (;;) {
        __asm__("wfi");
    }
}

// TIM2 Interrupt Service Routine (Vector #28 in startup_stm32f411vetx.s)
void TIM2_IRQHandler(void) {
    // Check if Update Interrupt Flag (UIF = Bit 0) is set
    if (TIM2_SR & (1U << 0)) {
        // Clear UIF flag (rc_w0: write 0 to clear)
        TIM2_SR &= ~(1U << 0);

        // Toggle PD12 LED every 500 ms (exact 1 Hz blink cycle)
        GPIOD_ODR ^= (1U << 12);
    }
}
