# STM32F411 – TIM2 Interrupt-Based LED Blinking

A bare-metal embedded C project demonstrating hardware timer interrupts, GPIO control, NVIC configuration, and low-power CPU operation on the **STM32F411 (ARM Cortex-M4)**.

## Project Overview

This project uses the STM32F411's TIM2 general-purpose timer to generate periodic update interrupts. The CPU enters Sleep mode using the `WFI` (Wait For Interrupt) instruction and wakes up whenever TIM2 generates an interrupt.

Inside the interrupt service routine (ISR), the onboard LED connected to PD12 is toggled.

The implementation uses **direct register-level programming without STM32 HAL or LL libraries**.

## Features

- Direct register-level programming.
- TIM2 32-bit hardware timer configuration.
- Timer prescaler and auto-reload configuration.
- Hardware-generated update interrupts.
- NVIC interrupt configuration.
- GPIO output configuration for PD12.
- Interrupt Service Routine implementation.
- CPU low-power Sleep mode using `WFI`.
- Debug support during Sleep mode using DBGMCU.

## Hardware Requirements

| Component | Description |
|---|---|
| Microcontroller | STM32F411 |
| Architecture | ARM Cortex-M4 |
| Timer | TIM2 |
| LED pin | PD12 |
| Debugger | ST-LINK |
| Development environment | STM32CubeIDE / ARM GCC |

## Working Principle

1. Enable the peripheral clocks for GPIOD and TIM2.
2. Configure PD12 as a general-purpose output.
3. Configure TIM2 prescaler to divide the timer clock.
4. Set the auto-reload register for a 500 ms timer period.
5. Generate an update event to load the prescaler.
6. Enable the TIM2 update interrupt.
7. Enable TIM2's interrupt in the NVIC.
8. Start TIM2.
9. Execute `WFI` to put the CPU into Sleep mode.
10. When TIM2 generates an update interrupt, the CPU wakes up and executes `TIM2_IRQHandler()`.
11. Clear the interrupt flag and toggle PD12.
12. Return from the interrupt and resume Sleep mode.

## Timer Configuration

Assuming the TIM2 input clock is 16 MHz:

| Parameter | Value |
|---|---:|
| TIM2 Clock | 16 MHz |
| Prescaler (PSC) | 15999 |
| Counter Frequency | 1 kHz |
| Timer Tick | 1 ms |
| Auto-Reload (ARR) | 499 |
| Interrupt Period | 500 ms |
| LED Toggle Interval | 500 ms |
| Complete Blink Cycle | 1 second |
| LED Blink Frequency | 1 Hz |

### Timer Calculation

**1. Prescaler calculation**

Timer counter frequency:

`16,000,000 / (15999 + 1) = 1000 Hz`

Therefore, each counter tick is 1 ms.

**2. Auto-reload calculation**

Update event frequency:

`1000 / (499 + 1) = 2 Hz`

Therefore:

`Interrupt interval = 500 ms`

Since the LED toggles every 500 ms, its complete ON-OFF cycle takes 1 second.

**Note:** These timings assume TIM2CLK is actually 16 MHz. The timer clock depends on the STM32 clock-tree configuration and APB1 prescaler. Verify the actual timer input clock before using these calculations.

## Important Registers Used

| Register | Purpose |
|---|---|
| RCC_AHB1ENR | Enable GPIO peripheral clock |
| RCC_APB1ENR | Enable TIM2 peripheral clock |
| GPIOD_MODER | Configure PD12 as output |
| GPIOD_ODR | Toggle the LED |
| TIM2_PSC | Configure timer prescaler |
| TIM2_ARR | Set timer period |
| TIM2_DIER | Enable update interrupt |
| TIM2_SR | Check and clear interrupt flag |
| TIM2_EGR | Generate update event |
| TIM2_CR1 | Enable timer counter |
| NVIC_ISER0 | Enable TIM2 interrupt |
| DBGMCU_CR | Keep debug functionality active during Sleep |

## Interrupt Configuration

- TIM2 interrupt number: IRQ 28
- NVIC enable register: NVIC_ISER0
- NVIC enable bit: 28
- Interrupt handler: `TIM2_IRQHandler()`
- Update interrupt flag: UIF (Bit 0)
- Update interrupt enable: UIE (Bit 0)

The startup assembly file must contain the correct TIM2 vector entry pointing to `TIM2_IRQHandler`.

## Low-Power Operation

The project uses the ARM Cortex-M4 instruction:

`__asm__("wfi");`

WFI puts the processor into Sleep mode until an eligible interrupt occurs.

TIM2 continues running and periodically wakes the processor. After the interrupt is serviced, the processor returns to the main loop and executes WFI again.

This demonstrates interrupt-driven operation instead of continuously polling the timer.

## Expected Output

- The onboard LED connected to PD12 toggles every 500 ms.
- LED ON duration: approximately 500 ms.
- LED OFF duration: approximately 500 ms.
- Complete blink cycle: approximately 1 second.

## Learning Outcomes

Through this project, I explored:

- STM32 peripheral register mapping.
- RCC peripheral clock management.
- GPIO register configuration.
- General-purpose timer operation.
- Prescaler and auto-reload calculations.
- ARM Cortex-M4 interrupt handling.
- NVIC interrupt management.
- Interrupt Service Routines.
- Low-power Sleep mode using WFI.
- Debugging considerations during low-power operation.

## Future Improvements

- Implement timer-based delays without blocking the CPU.
- Explore STM32 Stop mode and deeper low-power modes.
- Add UART debugging using USART2.
- Experiment with external interrupts using EXTI.
- Measure actual power consumption during Sleep mode.

## Author

**Hariharan B**

Electronics and Communication Engineering | Embedded Systems

- GitHub: https://github.com/hariharan07-uv
- LinkedIn: https://linkedin.com/in/hariharan-balakrishnan-401a66329

---

*Learning embedded systems one register at a time.*
