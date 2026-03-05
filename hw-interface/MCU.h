/*******************************************************************************
* (c) 2026, Infineon Technologies AG, or an affiliate of Infineon
* Technologies AG. All rights reserved.
* This software, associated documentation and materials ("Software") is
* owned by Infineon Technologies AG or one of its affiliates ("Infineon")
* and is protected by and subject to worldwide patent protection, worldwide
* copyright laws, and international treaty provisions. Therefore, you may use
* this Software only as provided in the license agreement accompanying the
* software package from which you obtained this Software. If no license
* agreement applies, then any use, reproduction, modification, translation, or
* compilation of this Software is prohibited without the express written
* permission of Infineon.
*
* Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
* IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
* INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
* THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
* SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
* Infineon reserves the right to make changes to the Software without notice.
* You are responsible for properly designing, programming, and testing the
* functionality and safety of your intended application of the Software, as
* well as complying with any legal requirements related to its use. Infineon
* does not guarantee that the Software will be free from intrusion, data theft
* or loss, or other breaches ("Security Breaches"), and Infineon shall have
* no liability arising out of any Security Breaches. Unless otherwise
* explicitly approved by Infineon, the Software may not be used in any
* application where a failure of the Product or any consequences of the use
* thereof can reasonably be expected to result in personal injury.
*******************************************************************************/


#pragma once

#include "cybsp.h"
#include "stdio.h"
#include "cy_em_eeprom.h"
#include "Controller.h"

enum
{   // ADC results   
    ADC_IG      = 0U,           // current per interleaved phase
    // ...,
    ADC_POT     = NOIC,         // potentiometer
    ADC_VG      = NOIC + 1U,    // ac voltage
    ADC_VOUT    = NOIC + 2U,    // output dc voltage
    ADC_IOUT    = NOIC + 3U,    // output dc current
    ADC_TEMP    = NOIC + 4U,    // temperature sensor
    
    ADC_MAX
};

typedef struct
{
    float32_t vout;     // [V/ticks]
    float32_t iout;     // [A/ticks]
    float32_t vg;       // [V/ticks], for three phase PFC, all phases will have the same scaling factor
    float32_t ig;       // [A/ticks], for three phase PFC, all phases will have the same scaling factor
    float32_t pot;      // [%/ticks]
    float32_t temp;     // [Celsius/ticks] for active IC, [1/ticks] for passive NTC
} MCU_ADC_SCALE_t;

typedef struct
{
  float32_t tcpwm;
} MCU_CLK_FRQ_t;  // [Hz]

typedef struct
{
    uint32_t count;         // [ticks]
    uint32_t period;        // [ticks]
    float32_t duty_cycle_coeff; // [ticks/%]
} MCU_TIMER_t;

typedef struct
{
    // Must use int32_t so overflow would be OK (using 32bit TCPWM)
    int32_t start;              // [ticks]
    int32_t stop;               // [ticks]
    int32_t duration_ticks;     // [ticks]

    float32_t duration_sec;         // [sec]
    float32_t util;                 // [%], utilization percentage

    float32_t sec_per_tick;         // [sec/tick], based on timer's frequency
    float32_t inv_max_time;         // [1/sec], inverse of max. time corresponding to 100% utilization
} MCU_TIME_CAP_t;

typedef struct
{
    IRQn_Type nvic_isr0;
    IRQn_Type nvic_isr1;
    uint32_t state;    
} MCU_INT_t;  // interrupts

typedef struct
{
	bool init_done;
	cy_stc_eeprom_config_t config;
    cy_en_em_eeprom_status_t status;
    cy_stc_eeprom_context_t context; 
} MCU_EEPROM_t;

typedef struct
{
    int32_t adc_results[ADC_MAX];
    MCU_ADC_SCALE_t adc_scale;
    MCU_CLK_FRQ_t clk;
    MCU_TIMER_t pwm;
    MCU_TIMER_t isr0;
    MCU_TIMER_t isr1;
    MCU_TIME_CAP_t isr0_exe;
    MCU_TIME_CAP_t isr1_exe;
    MCU_INT_t interrupt;
    MCU_EEPROM_t eeprom;
} MCU_t;

// Initializations
void MCU_Init();
void MCU_InitChipInfo();
void MCU_InitADCs();
void MCU_InitInterrupts();
void MCU_InitTimers();
void MCU_InitProtections();

// Time-critical control interrupts
void MCU_RunISR0(); // Fast, highest priority
void MCU_RunISR1(); // Slow, second highest priority

// Start/stop PWMs, ADCs, ISRs
void MCU_StartPeripherals();
void MCU_StopPeripherals();

// Enter/exit critical section
void MCU_EnterCriticalSection();
void MCU_ExitCriticalSection();

// Enter/exit high-z state
void MCU_GateDriverEnterHighZ();
void MCU_GateDriverExitHighZ();

// Open/close mechanical relay
void MCU_RelayOpen();
void MCU_RelayClose();

// Engage/release hardware fault reset
void MCU_FaultResetEngage();
void MCU_FaultResetRelease();

// Read/write flash
void MCU_FlashInit();
bool MCU_FlashReadParams(PARAMS_ID_t id, PARAMS_t *ram_data);
bool MCU_FlashWriteParams(PARAMS_t *ram_data);

// Handling execution time capture measurements
void MCU_StartTimeCap(MCU_TIME_CAP_t *time_cap);
void MCU_StopTimeCap(MCU_TIME_CAP_t *time_cap);
void MCU_ProcessTimeCapISR1(MCU_TIME_CAP_t *time_cap);

// Read adc results
extern void MCU_ReadADCResults();

#if (!ACTIVE_TEMP_SENSOR)
extern  TEMP_SENS_LUT_t     Temp_Sens_LUT;
#endif

static inline float32_t MCU_TempSensorCalc(float32_t adc_scaled)
{
    float32_t result;
#if (ACTIVE_TEMP_SENSOR) // Active IC
    result = adc_scaled - (ADC_OFFSET_TEMP/ADC_SCALE_TEMP);
#else // Passive NTC
    uint32_t index = SAT(1U, TEMP_SENS_LUT_WIDTH - 1U, (uint32_t)(adc_scaled * Temp_Sens_LUT.step_inv));
    float32_t input_index = Temp_Sens_LUT.step * index;
    result = Temp_Sens_LUT.val[index-1U] + (adc_scaled - input_index) * Temp_Sens_LUT.step_inv * (Temp_Sens_LUT.val[index] - Temp_Sens_LUT.val[index-1U]);
#endif
    return result;
}
