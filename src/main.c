#include "cmsis/stm32f4xx.h" // IWYU pragma: keep
#include "device_drivers/systick/systick.h"

int main(void) {
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
  (void)RCC->AHB1ENR;

  GPIOC->MODER &= ~(GPIO_MODER_MODE13);
  GPIOC->MODER |= GPIO_MODER_MODE13_0;

  while (1) {
    GPIOC->ODR ^= GPIO_ODR_OD13;

    systick_delay(500U);
  }

  return 0;
}
