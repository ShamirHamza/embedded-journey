#include <stdint.h>

void Reset_Handler(void);
void NMI_Handler(void);
void HardFault_Handler(void);
__attribute__((section(".isr_vector")))
const uint32_t vector_table[] = {
    0x20020000,                 /* 0: first msp */
    (uint32_t)Reset_Handler,    /* 1: Reset     */
    (uint32_t)NMI_Handler,   /* 2: NMI       */
    (uint32_t)HardFault_Handler    /* 3: HardFault */
};

void NMI_Handler(void)       { while (1) { } }
void HardFault_Handler(void) { while (1) { } }
void Reset_Handler(void)
{
    volatile uint32_t *rcc_ahb1enr = (volatile uint32_t *)0x40023830;
    volatile uint32_t *gpioa_moder = (volatile uint32_t *)0x40020000;
    volatile uint32_t *gpioa_odr   = (volatile uint32_t *)0x40020014;

    *rcc_ahb1enr = *rcc_ahb1enr | (1u<<0);/* 1. switch on port A       (1 line)  */

    *gpioa_moder = *gpioa_moder & ~(3u<<10);
     *gpioa_moder = *gpioa_moder | (1u<<10);/* 2. make PA5 an output     (2 lines) */

    *gpioa_odr = *gpioa_odr | (1u<<5);/* 3. drive PA5 high         (1 line)  */

    while (1) { }
}
