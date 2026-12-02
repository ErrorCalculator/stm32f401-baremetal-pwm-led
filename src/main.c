#include "stm32f4xx.h"

void traffic_light();
void LED_breathing_effect();

void delay(volatile uint32_t count) {
    while (count--) {
        __asm("nop");
    }
}

int main(void) {

    //traffic_light();
    LED_breathing_effect();
}

void traffic_light(){
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

    GPIOB-> MODER &= ~(3U << 24);
    GPIOB-> MODER |= (1U << 24);

    GPIOB-> MODER &= ~(3U << 26);
    GPIOB-> MODER |= (1U << 26);

    GPIOB-> MODER &= ~(3U << 28);
    GPIOB-> MODER |= (1U << 28);

    while (1) {
        GPIOB->ODR ^= (1U << 12); 
        delay(1000000);

        GPIOB->ODR ^= (1U << 13); 
        delay(1000000);

        GPIOB->ODR ^= (1U << 14); 
        delay(1000000);
    }
}

void LED_breathing_effect(){

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;



    GPIOA->MODER &= ~(3U << 16);
    GPIOA->MODER |= (2U << 16); 

    GPIOA->MODER &= ~(3U << 18);
    GPIOA->MODER |= (2U << 18);

    GPIOA->MODER &= ~(3U << 20);
    GPIOA->MODER |= (2U << 20);



    GPIOA->AFR[1] &= ~(0xFU << 0); 
    GPIOA->AFR[1] |= (1U << 0);

    GPIOA->AFR[1] &= ~(0xFU << 4); 
    GPIOA->AFR[1] |= (1U << 4);

    GPIOA->AFR[1] &= ~(0xFU << 8); 
    GPIOA->AFR[1] |= (1U << 8);



    TIM1->PSC = 16 - 1;       // Делим 16 МГц на 16 -> 1 тик = 1 микросекунда
    TIM1->ARR = 1000 - 1;     // Период = 1000 мкс (частота ШИМ = 1 кГц, глаз не видит мерцания)
    TIM1->CCR1 = 0; 
    TIM1->CCR2 = 0; 
    TIM1->CCR3 = 0; 



    TIM1->CCMR1 |= (6U << 4) | (6U << 12); // Канал 1 (биты 4-6) и Канал 2 (биты 12-14)
    TIM1->CCMR2 |= (6U << 4);



    TIM1->CCER |= (1U << 0) | (1U << 4) | (1U << 8);
    TIM1->BDTR |= TIM_BDTR_MOE;
      
    TIM1->CR1 |= (1U << 0);   // ЗАПУСК СЧЕТЧИКА ТАЙМЕРА!

    while (1)
    {
        for (TIM1->CCR1 = 0; TIM1->CCR1 < 1000; TIM1->CCR1++) {
            delay(2000);
        }
        for (TIM1->CCR1 = 1000; TIM1->CCR1 > 0; TIM1->CCR1--) {
            delay(2000);
        }

        for (TIM1->CCR2 = 0; TIM1->CCR2 < 1000; TIM1->CCR2++) {
            delay(2000);
        }
        for (TIM1->CCR2 = 1000; TIM1->CCR2 > 0; TIM1->CCR2--) {
            delay(2000);
        }

        for (TIM1->CCR3 = 0; TIM1->CCR3 < 1000; TIM1->CCR3++) {
            delay(2000);
        }
        for (TIM1->CCR3 = 1000; TIM1->CCR3 > 0; TIM1->CCR3--) {
            delay(2000);
        }
    }
   
}

