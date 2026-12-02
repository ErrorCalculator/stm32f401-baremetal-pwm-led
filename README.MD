# STM32F401 Bare-Metal GPIO & TIM1 PWM

Firmware written in pure C (CMSIS) without HAL/LL abstractions for **STM32F401CCU6 (WeAct Black Pill)**.

## Features
* **Discrete LEDs (`GPIOB`):** Direct `MODER` and `ODR` bit manipulation on `PB12`, `PB13`, `PB14`.
* **Hardware PWM (`TIM1`):** Smooth breathing effect across 3 independent channels (`PA8`, `PA9`, `PA10`) configured via `AFR[1]`, `CCMR1/2`, `CCER`, and `BDTR_MOE`.

## Hardware Pinout

| Pin | Function | Load |
| :--- | :--- | :--- |
| `PB12` – `PB14` | GPIO Output (Push-Pull) | LEDs via 220Ω resistors |
| `PA8` – `PA10` | `TIM1_CH1` – `TIM1_CH3` (AF1) | Red LEDs via 220Ω resistors |
