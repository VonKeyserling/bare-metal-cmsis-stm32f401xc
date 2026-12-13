#include "startup.h"

void Default_Handler() {
  while (1) {
  }
}

void Reset_Handler(void) {
  uint32_t *source_data = &_sidata;
  uint32_t *destination_data = &_sdata;

  while (destination_data < &_edata) {
    *destination_data++ = *source_data++;
  }

  source_data = &_sbss;

  while (source_data < &_ebss) {
    *source_data++ = 0;
  }

  SystemInit();

  main();

  while (1) {
  }
}
const ISR_t isr_vector[] __attribute__((used, section(".isr_vector"))) = {
    (ISR_t)&_estack,
    Reset_Handler,
    NMI_Handler,
    HardFault_Handler,
    MemManage_Handler,
    BusFault_Handler,
    UsageFault_Handler,
    0, /* 0x1C - reservado */
    0, /* 0x20 - reservado */
    0, /* 0x24 - reservado */
    0, /* 0x28 - reservado */
    SVC_Handler,
    DebugMon_Handler,
    0, /* 0x34 - reservado */
    PendSV_Handler,
    SysTick_Handler,
    /* Interrupções externas (periféricos) */
    WWDG_IRQHandler, /* 0x40 - IRQ 0 */
    PVD_IRQHandler,
    TAMP_STAMP_IRQHandler,
    RTC_WKUP_IRQHandler,
    FLASH_IRQHandler,
    RCC_IRQHandler,
    EXTI0_IRQHandler,
    EXTI1_IRQHandler,
    EXTI2_IRQHandler,
    EXTI3_IRQHandler,
    EXTI4_IRQHandler,
    DMA1_Stream0_IRQHandler,
    DMA1_Stream1_IRQHandler,
    DMA1_Stream2_IRQHandler,
    DMA1_Stream3_IRQHandler,
    DMA1_Stream4_IRQHandler,
    DMA1_Stream5_IRQHandler,
    DMA1_Stream6_IRQHandler,
    ADC_IRQHandler,
    0, 0, 0, 0, /* IRQs 19..22 - reservadas no F401CC */
    EXTI9_5_IRQHandler,
    TIM1_BRK_TIM9_IRQHandler,
    TIM1_UP_TIM10_IRQHandler,
    TIM1_TRG_COM_TIM11_IRQHandler,
    TIM1_CC_IRQHandler,
    TIM2_IRQHandler,
    TIM3_IRQHandler,
    TIM4_IRQHandler,
    I2C1_EV_IRQHandler,
    I2C1_ER_IRQHandler,
    I2C2_EV_IRQHandler,
    I2C2_ER_IRQHandler,
    SPI1_IRQHandler,
    SPI2_IRQHandler,
    USART1_IRQHandler,
    USART2_IRQHandler,
    0, /* IRQ 39 - USART3 não existe no F401CC */
    EXTI15_10_IRQHandler,
    RTC_Alarm_IRQHandler,
    OTG_FS_WKUP_IRQHandler,
    0, 0, 0, 0, /* IRQs 43..46 - reservadas */
    DMA1_Stream7_IRQHandler,
    0, /* IRQ 48 - reservada */
    SDIO_IRQHandler,
    TIM5_IRQHandler,
    SPI3_IRQHandler,
    0, 0, 0, 0, /* IRQs 52..55 - reservadas */
    DMA2_Stream0_IRQHandler,
    DMA2_Stream1_IRQHandler,
    DMA2_Stream2_IRQHandler,
    DMA2_Stream3_IRQHandler,
    DMA2_Stream4_IRQHandler,
    0, 0, 0, 0, 0, 0, /* IRQs 61..66 - 6 reservadas (estavam 5) */
    OTG_FS_IRQHandler,
    DMA2_Stream5_IRQHandler,
    DMA2_Stream6_IRQHandler,
    DMA2_Stream7_IRQHandler,
    USART6_IRQHandler,
    I2C3_EV_IRQHandler,
    I2C3_ER_IRQHandler,
    0, 0, 0, 0, 0, 0, 0, /* IRQs 74..80 - 7 reservadas */
    FPU_IRQHandler,
    0, 0, /* IRQs 82..83 - 2 reservadas */
    SPI4_IRQHandler /* IRQ 84 - última entrada (101 no total) */
};
