#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>
#include "cmsis/stm32f4xx.h" // IWYU pragma: keep

void systick_delay(uint32_t delay_ms);

#endif
