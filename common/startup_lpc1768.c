/* Minimal startup for NXP LPC1768 (Cortex-M3) */
#include <stdint.h>

/* ---- Extern symbols from the linker script ---- */
extern uint32_t _estack;      /* initial MSP value (top of SRAM)            */
extern uint32_t _sidata;      /* LMA of .data in FLASH                      */
extern uint32_t _sdata;       /* VMA start of .data in SRAM                 */
extern uint32_t _edata;       /* VMA end   of .data in SRAM                 */
extern uint32_t _sbss;        /* VMA start of .bss in SRAM                  */
extern uint32_t _ebss;        /* VMA end   of .bss in SRAM                  */

/* ---- Forward decls ---- */
void Reset_Handler(void);
void Default_Handler(void);
void SystemInit(void) __attribute__((weak));   /* optional; weak no-op */
int  main(void);

/* ---- Core exception handlers (weak → Default_Handler) ---- */
void NMI_Handler(void)                __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)          __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)          __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)           __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void)         __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)                __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)           __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)             __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)            __attribute__((weak, alias("Default_Handler")));

/* ---- LPC1768 IRQ handlers (weak → Default_Handler) ---- */
/* Order must match the device vector table order */
void WDT_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void TIMER0_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void TIMER1_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void TIMER2_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void TIMER3_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void UART0_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void UART1_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void UART2_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void UART3_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void PWM1_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void I2C0_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void I2C1_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void I2C2_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void SPI_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));  /* legacy SPI */
void SSP0_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void SSP1_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void PLL0_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void RTC_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void EINT0_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void EINT1_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void EINT2_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void EINT3_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void ADC_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void BOD_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void USB_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void CAN_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void DMA_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void I2S_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void ENET_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void RIT_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void MCPWM_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void QEI_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void PLL1_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void USBActivity_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void CANActivity_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));

/* ---- Vector table ----
 * Keep the section name ".isr_vector_tbl" to match your linker script.
 */
typedef void (*isr_ptr_t)(void);

__attribute__((section(".isr_vector_tbl")))
const isr_ptr_t vector_tbl[] = {
    /* Initial stack pointer */
    (isr_ptr_t)&_estack,

    /* Core exceptions */
    Reset_Handler,          /* Reset */
    NMI_Handler,            /* NMI */
    HardFault_Handler,      /* HardFault */
    MemManage_Handler,      /* MemManage */
    BusFault_Handler,       /* BusFault */
    UsageFault_Handler,     /* UsageFault */
    0, 0, 0, 0,             /* Reserved */
    SVC_Handler,            /* SVCall */
    DebugMon_Handler,       /* Debug Monitor */
    0,                      /* Reserved */
    PendSV_Handler,         /* PendSV */
    SysTick_Handler,        /* SysTick */

    /* Device IRQs (LPC1768 order) */
    WDT_IRQHandler,         /* 0  */
    TIMER0_IRQHandler,      /* 1  */
    TIMER1_IRQHandler,      /* 2  */
    TIMER2_IRQHandler,      /* 3  */
    TIMER3_IRQHandler,      /* 4  */
    UART0_IRQHandler,       /* 5  */
    UART1_IRQHandler,       /* 6  */
    UART2_IRQHandler,       /* 7  */
    UART3_IRQHandler,       /* 8  */
    PWM1_IRQHandler,        /* 9  */
    I2C0_IRQHandler,        /* 10 */
    I2C1_IRQHandler,        /* 11 */
    I2C2_IRQHandler,        /* 12 */
    SPI_IRQHandler,         /* 13 */
    SSP0_IRQHandler,        /* 14 */
    SSP1_IRQHandler,        /* 15 */
    PLL0_IRQHandler,        /* 16 */
    RTC_IRQHandler,         /* 17 */
    EINT0_IRQHandler,       /* 18 */
    EINT1_IRQHandler,       /* 19 */
    EINT2_IRQHandler,       /* 20 */
    EINT3_IRQHandler,       /* 21 */
    ADC_IRQHandler,         /* 22 */
    BOD_IRQHandler,         /* 23 */
    USB_IRQHandler,         /* 24 */
    CAN_IRQHandler,         /* 25 */
    DMA_IRQHandler,         /* 26 */
    I2S_IRQHandler,         /* 27 */
    ENET_IRQHandler,        /* 28 */
    RIT_IRQHandler,         /* 29 */
    MCPWM_IRQHandler,       /* 30 */
    QEI_IRQHandler,         /* 31 */
    PLL1_IRQHandler,        /* 32 */
    USBActivity_IRQHandler, /* 33 */
    CANActivity_IRQHandler  /* 34 */
    /* If your toolchain/CMSIS expects more entries, append 0 or Default_Handler */
};

/* ---- Default handler ---- */
void Default_Handler(void)
{
    while (1) {
        /* hang */
    }
}

/* ---- Reset handler ---- */
void Reset_Handler(void)
{
    /* Optionally set up clocks, PLL, etc. (weak no-op by default) */
    SystemInit();

    /* Copy .data from FLASH (LMA = _sidata) to SRAM (VMA = _sdata.._edata) */
    uint32_t *src  = (uint32_t *)&_sidata;
    uint32_t *dest = (uint32_t *)&_sdata;
    while (dest < (uint32_t *)&_edata) {
        *dest++ = *src++;
    }

    /* Zero .bss */
    dest = (uint32_t *)&_sbss;
    while (dest < (uint32_t *)&_ebss) {
        *dest++ = 0u;
    }

    /* Call main */
    (void)main();

    /* If main returns, loop forever */
    while (1) { }
}

/* Weak no-op SystemInit so you can provide your own later */
void SystemInit(void) { }
