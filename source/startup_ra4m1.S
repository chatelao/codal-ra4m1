    .syntax unified
    .cpu cortex-m4
    .thumb

    .section .isr_vector, "a", %progbits
    .align 2
    .global __isr_vector
__isr_vector:
    .word __StackTop            /* Top of Stack */
    .word Reset_Handler         /* Reset Handler */
    .word NMI_Handler           /* NMI Handler */
    .word HardFault_Handler     /* Hard Fault Handler */
    .word MemManage_Handler     /* MPU Fault Handler */
    .word BusFault_Handler      /* Bus Fault Handler */
    .word UsageFault_Handler    /* Usage Fault Handler */
    .word 0                     /* Reserved */
    .word 0                     /* Reserved */
    .word 0                     /* Reserved */
    .word 0                     /* Reserved */
    .word SVC_Handler           /* SVCall Handler */
    .word DebugMon_Handler      /* Debug Monitor Handler */
    .word 0                     /* Reserved */
    .word PendSV_Handler        /* PendSV Handler */
    .word SysTick_Handler       /* SysTick Handler */

    /* RA4M1 ICU External Interrupts (IRQ 0..31) */
    .word ICU_IRQ0_Handler
    .word ICU_IRQ1_Handler
    .word ICU_IRQ2_Handler
    .word ICU_IRQ3_Handler
    .word ICU_IRQ4_Handler
    .word ICU_IRQ5_Handler
    .word ICU_IRQ6_Handler
    .word ICU_IRQ7_Handler
    .word ICU_IRQ8_Handler
    .word ICU_IRQ9_Handler
    .word ICU_IRQ10_Handler
    .word ICU_IRQ11_Handler
    .word ICU_IRQ12_Handler
    .word ICU_IRQ13_Handler
    .word ICU_IRQ14_Handler
    .word ICU_IRQ15_Handler
    .word ICU_IRQ16_Handler
    .word ICU_IRQ17_Handler
    .word ICU_IRQ18_Handler
    .word ICU_IRQ19_Handler
    .word ICU_IRQ20_Handler
    .word ICU_IRQ21_Handler
    .word ICU_IRQ22_Handler
    .word ICU_IRQ23_Handler
    .word ICU_IRQ24_Handler
    .word ICU_IRQ25_Handler
    .word ICU_IRQ26_Handler
    .word ICU_IRQ27_Handler
    .word ICU_IRQ28_Handler
    .word ICU_IRQ29_Handler
    .word ICU_IRQ30_Handler
    .word ICU_IRQ31_Handler

    .section .text.Reset_Handler
    .weak Reset_Handler
    .type Reset_Handler, %function
Reset_Handler:
    /* Relocate vector table to app start (0x00004000) */
    ldr r0, =0xE000ED08
    ldr r1, =__isr_vector
    str r1, [r0]
    dsb
    isb

    /* Copy .data from FLASH to RAM */
    ldr r0, =__data_start__
    ldr r1, =__data_end__
    ldr r2, =__etext
    b 2f
1:
    ldr r3, [r2], #4
    str r3, [r0], #4
2:
    cmp r0, r1
    blo 1b

    /* Zero .bss */
    ldr r0, =__bss_start__
    ldr r1, =__bss_end__
    movs r2, #0
    b 4f
3:
    str r2, [r0], #4
4:
    cmp r0, r1
    blo 3b

    bl SystemInit
    bl __libc_init_array
    bl main
5:
    b 5b

    .macro def_irq_handler handler_name
    .weak \handler_name
    .thumb_set \handler_name, Default_Handler
    .endm

    .section .text.Default_Handler, "ax", %progbits
Default_Handler:
    b Default_Handler

    def_irq_handler NMI_Handler
    def_irq_handler HardFault_Handler
    def_irq_handler MemManage_Handler
    def_irq_handler BusFault_Handler
    def_irq_handler UsageFault_Handler
    def_irq_handler SVC_Handler
    def_irq_handler DebugMon_Handler
    def_irq_handler PendSV_Handler
    def_irq_handler SysTick_Handler
    def_irq_handler ICU_IRQ0_Handler
    def_irq_handler ICU_IRQ1_Handler
    def_irq_handler ICU_IRQ2_Handler
    def_irq_handler ICU_IRQ3_Handler
    def_irq_handler ICU_IRQ4_Handler
    def_irq_handler ICU_IRQ5_Handler
    def_irq_handler ICU_IRQ6_Handler
    def_irq_handler ICU_IRQ7_Handler
    def_irq_handler ICU_IRQ8_Handler
    def_irq_handler ICU_IRQ9_Handler
    def_irq_handler ICU_IRQ10_Handler
    def_irq_handler ICU_IRQ11_Handler
    def_irq_handler ICU_IRQ12_Handler
    def_irq_handler ICU_IRQ13_Handler
    def_irq_handler ICU_IRQ14_Handler
    def_irq_handler ICU_IRQ15_Handler
    def_irq_handler ICU_IRQ16_Handler
    def_irq_handler ICU_IRQ17_Handler
    def_irq_handler ICU_IRQ18_Handler
    def_irq_handler ICU_IRQ19_Handler
    def_irq_handler ICU_IRQ20_Handler
    def_irq_handler ICU_IRQ21_Handler
    def_irq_handler ICU_IRQ22_Handler
    def_irq_handler ICU_IRQ23_Handler
    def_irq_handler ICU_IRQ24_Handler
    def_irq_handler ICU_IRQ25_Handler
    def_irq_handler ICU_IRQ26_Handler
    def_irq_handler ICU_IRQ27_Handler
    def_irq_handler ICU_IRQ28_Handler
    def_irq_handler ICU_IRQ29_Handler
    def_irq_handler ICU_IRQ30_Handler
    def_irq_handler ICU_IRQ31_Handler
