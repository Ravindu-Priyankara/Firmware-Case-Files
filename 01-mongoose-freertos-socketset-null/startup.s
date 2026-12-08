.syntax unified
.cpu cortex-m3
.thumb

.global g_pfnVectors
.global Reset_Handler
.global HardFault_Handler

.extern main
.extern vPortSVCHandler
.extern xPortPendSVHandler
.extern xPortSysTickHandler

.section .isr_vector, "a", %progbits
.type g_pfnVectors, %object
g_pfnVectors:
    .word _estack
    .word Reset_Handler
    .word Default_Handler          /* NMI */
    .word HardFault_Handler        /* HardFault */
    .word Default_Handler          /* MemManage */
    .word Default_Handler          /* BusFault */
    .word Default_Handler          /* UsageFault */
    .word 0
    .word 0
    .word 0
    .word 0
    .word vPortSVCHandler          /* SVCall (FreeRTOS) */
    .word Default_Handler          /* DebugMonitor */
    .word 0
    .word xPortPendSVHandler       /* PendSV (FreeRTOS) */
    .word xPortSysTickHandler      /* SysTick (FreeRTOS) */

.section .text.Reset_Handler
.type Reset_Handler, %function
Reset_Handler:
    ldr r0, =_sdata
    ldr r1, =_edata
    ldr r2, =_etext
1:
    cmp r0, r1
    ittt lt
    ldrlt r3, [r2], #4
    strlt r3, [r0], #4
    blt 1b

    ldr r0, =_sbss
    ldr r1, =_ebss
    movs r2, #0
2:
    cmp r0, r1
    itt lt
    strlt r2, [r0], #4
    blt 2b

    bl main
    b .

.section .text.Handlers
.type HardFault_Handler, %function
HardFault_Handler:
    bkpt #0
    b .

.type Default_Handler, %function
Default_Handler:
    b .

