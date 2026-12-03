#ifndef RA4M1_REGS_H
#define RA4M1_REGS_H

#include <stdint.h>

#define __IO volatile
#define __I  volatile const
#define __O  volatile

/* ---- ARM Cortex-M4 Core Registers ---- */
typedef struct {
    __I  uint32_t CPUID;
    __IO uint32_t ICSR;
    __IO uint32_t VTOR;
    __IO uint32_t AIRCR;
    __IO uint32_t SCR;
    __IO uint32_t CCR;
    __IO uint8_t  SHP[12];
    __IO uint32_t SHCSR;
    __IO uint32_t CFSR;
    __IO uint32_t HFSR;
    __IO uint32_t DFSR;
    __IO uint32_t MMFAR;
    __IO uint32_t BFAR;
    __IO uint32_t AFSR;
    __I  uint32_t PFR[2];
    __I  uint32_t DFR;
    __I  uint32_t ADR;
    __I  uint32_t MMFR[4];
    __I  uint32_t ISAR[5];
    uint32_t RESERVED0[5];
    __IO uint32_t CPACR;
} SCB_Type;

typedef struct {
    __IO uint32_t ISER[8];
    uint32_t RESERVED0[24];
    __IO uint32_t ICER[8];
    uint32_t RESERVED1[24];
    __IO uint32_t ISPR[8];
    uint32_t RESERVED2[24];
    __IO uint32_t ICPR[8];
    uint32_t RESERVED3[24];
    __IO uint32_t IABR[8];
    uint32_t RESERVED4[56];
    __IO uint8_t  IP[240];
} NVIC_Type;

#define SCB_BASE   (0xE000ED00UL)
#define NVIC_BASE  (0xE000E100UL)
#define SCB        ((SCB_Type *)SCB_BASE)
#define NVIC       ((NVIC_Type *)NVIC_BASE)
#define SCB_ICSR_VECTACTIVE_Msk (0x1FFUL)

static inline void NVIC_EnableIRQ(int32_t IRQn) {
    if (IRQn >= 0) {
        NVIC->ISER[((uint32_t)IRQn) >> 5] = (1UL << (((uint32_t)IRQn) & 0x1FUL));
    }
}

static inline void NVIC_DisableIRQ(int32_t IRQn) {
    if (IRQn >= 0) {
        NVIC->ICER[((uint32_t)IRQn) >> 5] = (1UL << (((uint32_t)IRQn) & 0x1FUL));
    }
}

static inline void NVIC_ClearPendingIRQ(int32_t IRQn) {
    if (IRQn >= 0) {
        NVIC->ICPR[((uint32_t)IRQn) >> 5] = (1UL << (((uint32_t)IRQn) & 0x1FUL));
    }
}

static inline void NVIC_SetPriority(int32_t IRQn, uint32_t priority) {
    if (IRQn >= 0) {
        NVIC->IP[(uint32_t)IRQn] = (uint8_t)((priority << 4) & 0xFFUL);
    }
}

static inline void NVIC_SystemReset(void) {
    __asm volatile ("dsb 0xF" : : : "memory");
    SCB->AIRCR = (0x5FAUL << 16) | (SCB->AIRCR & (7UL << 8)) | (1UL << 2);
    __asm volatile ("dsb 0xF" : : : "memory");
    while (1) { __asm volatile ("nop"); }
}

/* ---- Renesas RA4M1 System & Clock Registers ---- */
#define R_SYSTEM_BASE   (0x4001E000UL)
#define R_SCKDIVCR      (*(__IO uint32_t *)(R_SYSTEM_BASE + 0x020UL))
#define R_SCKSCR        (*(__IO uint8_t  *)(R_SYSTEM_BASE + 0x026UL))
#define R_MOSCCR        (*(__IO uint8_t  *)(R_SYSTEM_BASE + 0x032UL))
#define R_HOCOCR        (*(__IO uint8_t  *)(R_SYSTEM_BASE + 0x036UL))
#define R_HOCOWTCR      (*(__IO uint8_t  *)(R_SYSTEM_BASE + 0x037UL))
#define R_OSCSF         (*(__I  uint8_t  *)(R_SYSTEM_BASE + 0x03CUL))
#define R_PRCR          (*(__IO uint16_t *)(R_SYSTEM_BASE + 0x3FEUL))

/* Module Stop Control Registers */
#define R_MSTPCRA       (*(__IO uint32_t *)(0x4001E01CUL))
#define R_MSTPCRB       (*(__IO uint32_t *)(0x40047000UL))
#define R_MSTPCRC       (*(__IO uint32_t *)(0x40047004UL))
#define R_MSTPCRD       (*(__IO uint32_t *)(0x40047008UL))

/* Interrupt Controller (ICU) Event Link Registers */
#define R_IELSR(n)      (*(__IO uint32_t *)(0x40006300UL + ((uint32_t)(n) * 4UL)))

/* ---- Pin Function Select (PFS) & Port Control ---- */
#define R_PFS_BASE      (0x40040800UL)
#define R_PMISC_PWPR    (*(__IO uint8_t *)(0x40040D03UL))

static inline volatile uint32_t *ra4m1_pfs_reg(uint8_t port, uint8_t pin) {
    return (volatile uint32_t *)(R_PFS_BASE + ((uint32_t)port * 0x40UL) + ((uint32_t)pin * 4UL));
}

#define PFS_PODR        (1UL << 0)
#define PFS_PIDR        (1UL << 1)
#define PFS_PDR         (1UL << 2)
#define PFS_PCR         (1UL << 4)
#define PFS_NCODR       (1UL << 6)
#define PFS_ASEL        (1UL << 15)
#define PFS_PMR         (1UL << 16)
#define PFS_PSEL_SHIFT  (24)
#define PFS_PSEL_MASK   (0x1FUL << 24)

/* ---- General PWM Timer (GPT0, 32-bit) ---- */
typedef struct {
    __IO uint32_t GTWP;
    __IO uint32_t GTSTR;
    __IO uint32_t GTSTP;
    __IO uint32_t GTCLR;
    __IO uint32_t GTSSR;
    __IO uint32_t GTPSR;
    __IO uint32_t GTCSR;
    __IO uint32_t GTUPSR;
    __IO uint32_t GTDNSR;
    __IO uint32_t GTICASR;
    __IO uint32_t GTICBSR;
    __IO uint32_t GTCR;
    __IO uint32_t GTUDDTYC;
    __IO uint32_t GTIOR;
    __IO uint32_t GTINTAD;
    __IO uint32_t GTST;
    __IO uint32_t GTBER;
    uint32_t RESERVED0;
    __IO uint32_t GTCNT;
    __IO uint32_t GTCCRA;
    __IO uint32_t GTCCRB;
    __IO uint32_t GTCCRC;
    __IO uint32_t GTCCRD;
    __IO uint32_t GTCCRE;
    __IO uint32_t GTCCRF;
    __IO uint32_t GTPR;
    __IO uint32_t GTPBR;
} R_GPT0_Type;

#define R_GPT0          ((R_GPT0_Type *)0x40078000UL)
#define R_GPT1          ((R_GPT0_Type *)0x40078100UL)

/* ---- 14-bit ADC (ADC140) ---- */
typedef struct {
    __IO uint16_t ADCSR;
    uint16_t RESERVED0;
    __IO uint16_t ADANSA0;
    __IO uint16_t ADANSA1;
    __IO uint16_t ADADS0;
    __IO uint16_t ADADS1;
    __IO uint8_t  ADADC;
    uint8_t  RESERVED1;
    __IO uint16_t ADCER;
    __IO uint16_t ADSTRGR;
    __IO uint16_t ADEXICR;
    __IO uint16_t ADANSB0;
    __IO uint16_t ADANSB1;
    __IO uint16_t ADDBLDR;
    __I  uint16_t ADTSDR;
    __I  uint16_t ADOCDR;
    __I  uint16_t ADRD;
    __I  uint16_t ADDR[28];
} R_ADC0_Type;

#define R_ADC0          ((R_ADC0_Type *)0x4005C000UL)

/* ---- I2C Bus Interface (IIC1) ---- */
typedef struct {
    __IO uint8_t ICCR1;
    __IO uint8_t ICCR2;
    __IO uint8_t ICMR1;
    __IO uint8_t ICMR2;
    __IO uint8_t ICMR3;
    __IO uint8_t ICFER;
    __IO uint8_t ICSER;
    __IO uint8_t ICIER;
    __IO uint8_t ICSR1;
    __IO uint8_t ICSR2;
    __IO uint8_t SARL0;
    __IO uint8_t SARU0;
    __IO uint8_t SARL1;
    __IO uint8_t SARU1;
    __IO uint8_t SARL2;
    __IO uint8_t SARU2;
    __IO uint8_t ICBRH;
    __IO uint8_t ICBRL;
    __IO uint8_t ICDRT;
    __I  uint8_t ICDRR;
} R_IIC_Type;

#define R_IIC0          ((R_IIC_Type *)0x40053000UL)
#define R_IIC1          ((R_IIC_Type *)0x40053100UL)

/* ---- Serial Peripheral Interface (SPI1) ---- */
typedef struct {
    __IO uint8_t  SPCR;
    __IO uint8_t  SSLP;
    __IO uint8_t  SPPCR;
    __IO uint8_t  SPSR;
    __IO uint32_t SPDR;
    __IO uint8_t  SPSCR;
    __IO uint8_t  SPSSR;
    __IO uint8_t  SPBR;
    __IO uint8_t  SPDCR;
    __IO uint8_t  SPCKD;
    __IO uint8_t  SSLND;
    __IO uint8_t  SPND;
    __IO uint8_t  SPCR2;
    __IO uint16_t SPCMD[8];
} R_SPI_Type;

#define R_SPI0          ((R_SPI_Type *)0x40072000UL)
#define R_SPI1          ((R_SPI_Type *)0x40072100UL)

/* ---- Operational Amplifier (OPAMP, 0x40086000) ---- */
typedef struct {
    uint8_t RESERVED0[8];
    __IO uint8_t AMPMC;     /* +0x08: Mode Control (bit 7 AMPSP: 0=LowPower, 1=HighSpeed) */
    __IO uint8_t AMPTRS;    /* +0x09: Trigger Select */
    __IO uint8_t AMPC;      /* +0x0A: Control (bit 0 AMPE0..bit 3 AMPE3) */
    __I  uint8_t AMPMON;    /* +0x0B: Monitor (bit 0 AMPMON0..bit 3 AMPMON3) */
} R_OPAMP_Type;

#define R_OPAMP         ((R_OPAMP_Type *)0x40086000UL)

/* ---- Low-Power Analog Comparator (ACMPLP, 0x40085E00) ---- */
typedef struct {
    __IO uint8_t COMPMDR;   /* +0x00: Mode (C0ENB, C0WDE, C0MON, C1ENB, C1WDE, C1MON) */
    __IO uint8_t COMPFIR;   /* +0x01: Filter Control */
    __IO uint8_t COMPOCR;   /* +0x02: Output Control */
    uint8_t RESERVED0;
    __IO uint8_t COMPSEL0;  /* +0x04: Input Select */
    __IO uint8_t COMPSEL1;  /* +0x05: Reference Voltage Select */
} R_ACMPLP_Type;

#define R_ACMPLP        ((R_ACMPLP_Type *)0x40085E00UL)

/* ---- 12-bit D/A Converter (DAC12, 0x4005E000) ---- */
typedef struct {
    __IO uint16_t DADR0;    /* +0x00: Data Register 0 */
    uint16_t RESERVED0;
    __IO uint8_t  DACR;     /* +0x04: Control Register (bit 6 DAOE0) */
    __IO uint8_t  DADPR;    /* +0x05: Data Format Select */
    __IO uint8_t  DAADSCR;  /* +0x06: A/D Sync Control */
    __IO uint8_t  DAVREFCR; /* +0x07: VREF Control */
} R_DAC_Type;

#define R_DAC           ((R_DAC_Type *)0x4005E000UL)

#endif
