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

#include "HardwareIface.h"
#include "Controller.h"
#include "cy_gpio.h"
#include "probe_scope.h"
#include "ScopeData.h"

void MCU_Init()
{
    MCU_InitChipInfo();
    MCU_InitADCs();
    MCU_InitInterrupts();
    MCU_InitTimers();
    MCU_InitProtections();
    ProbeScope_Init((uint32_t)params.sys.samp.fs0);
    ScopeData_Init();
    //Variables Initialization
    vars.cmd_ext = 1.0f;
}

void MCU_InitChipInfo()
{
    kit_info.chip_id = Cy_SysLib_GetDevice();
    kit_info.chip_id <<= 16;
    kit_info.chip_id |= Cy_SysLib_GetDeviceRevision();
}

void MCU_InitADCs()
{
    // ADC conversion coefficients .............................................
    hw.mcu.adc_scale.vout = (ADC_VREF_GAIN * CY_CFG_PWR_VDDA_MV * 1.0E-3f) / ((1<<12U) * ADC_SCALE_VOUT);   // [V/ticks]
    hw.mcu.adc_scale.iout = (ADC_VREF_GAIN * CY_CFG_PWR_VDDA_MV * 1.0E-3f) / ((1<<12U) * ADC_SCALE_IOUT);   // [A/ticks]
    hw.mcu.adc_scale.vg = (ADC_VREF_GAIN * CY_CFG_PWR_VDDA_MV * 1.0E-3f) / ((1<<12U) * ADC_SCALE_VG);       // [V/ticks]
    hw.mcu.adc_scale.ig = (ADC_VREF_GAIN * CY_CFG_PWR_VDDA_MV * 1.0E-3f) / ((1<<12U) * ADC_SCALE_IG);       // [A/ticks]
    hw.mcu.adc_scale.pot = 1.0f / (1<<12U);  // [1/ticks]                                                                // [%/ticks]
#if (ACTIVE_TEMP_SENSOR)
    hw.mcu.adc_scale.temp = (ADC_VREF_GAIN * CY_CFG_PWR_VDDA_MV * 1.0E-3f) / ((1<<12U) * ADC_SCALE_TEMP);   // [C/ticks]
#else
    hw.mcu.adc_scale.temp = 1.0f / (1<<12U); // [1/ticks]
#endif 
    // Configure ADC modules ...................................................
    (void) Cy_HPPASS_AC_Start(0U, 1000U);
}

void MCU_InitInterrupts()
{
    // Interrupt callbacks and priorities (higher value = lower urgency) .......
    // Fast control loop:
	cy_stc_sysint_t PFC_FAST_cfg = { .intrSrc = PFC_FAST_IRQ, .intrPriority = 0 };
	Cy_SysInt_Init(&PFC_FAST_cfg, MCU_RunISR0);

    // Slow control loop:
    cy_stc_sysint_t PFC_SLOW_cfg = { .intrSrc = PFC_SLOW_IRQ, .intrPriority = 1 };
    Cy_SysInt_Init(&PFC_SLOW_cfg, MCU_RunISR1);

    // NVIC connections ........................................................
    hw.mcu.interrupt.nvic_isr0 = PFC_FAST_cfg.intrSrc;
    hw.mcu.interrupt.nvic_isr1 = PFC_SLOW_cfg.intrSrc;
}

void MCU_InitTimers()
{
    // Clock frequencies .......................................................
    hw.mcu.clk.tcpwm = Cy_SysClk_PeriPclkGetFrequency((en_clk_dst_t)CLK_TCPWM_GRP_NUM, CY_SYSCLK_DIV_8_BIT, CLK_TCPWM_NUM); // [Hz]

    // Timer calculations ......................................................
    hw.mcu.pwm.count = 0U;
    hw.mcu.pwm.period = ((uint32_t)(hw.mcu.clk.tcpwm * params.sys.samp.tpwm))&(~((uint32_t)(0x1))); // must be even
    hw.mcu.pwm.duty_cycle_coeff = (float32_t)(hw.mcu.pwm.period >> 1);
    hw.mcu.isr0.count = 0U;
    hw.mcu.isr0.period = hw.mcu.pwm.period * params.sys.samp.fpwm_fs0_ratio;
    hw.mcu.isr0.duty_cycle_coeff = (float32_t)(hw.mcu.isr0.period);
    hw.mcu.isr1.count = 0U;
    hw.mcu.isr1.period = hw.mcu.isr0.period * params.sys.samp.fs0_fs1_ratio;
    hw.mcu.isr1.duty_cycle_coeff = (float32_t)(hw.mcu.isr1.period);
    hw.mcu.isr0_exe.sec_per_tick = (1.0f / hw.mcu.clk.tcpwm);   // [sec/ticks]
    hw.mcu.isr0_exe.inv_max_time = params.sys.samp.fs0;         // [1/sec]
    hw.mcu.isr1_exe.sec_per_tick = (1.0f / hw.mcu.clk.tcpwm);   // [sec/ticks]
    hw.mcu.isr1_exe.inv_max_time = params.sys.samp.fs1;         // [1/sec]

    // Configure timers (TCPWMs)
    Cy_TCPWM_Counter_Init(PFC_SLOW_HW, PFC_SLOW_NUM, &PFC_SLOW_config);
    Cy_TCPWM_Counter_SetPeriod(PFC_SLOW_HW, PFC_SLOW_NUM, params.sys.samp.fs0_fs1_ratio - 1U);

    Cy_TCPWM_Counter_Init(PFC_FAST_HW, PFC_FAST_NUM, &PFC_FAST_config);
    Cy_TCPWM_Counter_SetPeriod(PFC_FAST_HW, PFC_FAST_NUM, params.sys.samp.fpwm_fs0_ratio - 1U);

    for (uint8_t idx = 0U; idx < NOIP; ++idx)
    {
        Cy_TCPWM_PWM_Init(PFC_PWM_HW[idx], PFC_PWM_NUM[idx], PFC_PWM_Config[idx]);
        Cy_TCPWM_PWM_SetPeriod0(PFC_PWM_HW[idx], PFC_PWM_NUM[idx], hw.mcu.pwm.period >> 1);           // Triangle carrier
        Cy_TCPWM_PWM_SetCompare0Val(PFC_PWM_HW[idx], PFC_PWM_NUM[idx], hw.mcu.pwm.period >> 1);       // Start with duty cycle = 100%
        Cy_TCPWM_PWM_SetCompare0BufVal(PFC_PWM_HW[idx], PFC_PWM_NUM[idx], hw.mcu.pwm.period >> 1);    // Start with duty cycle = 100%
       	Cy_TCPWM_PWM_SetCompare1Val(PFC_PWM_HW[idx], PFC_PWM_NUM[idx], (hw.mcu.pwm.period - 1) / NOIP);
        Cy_TCPWM_InputTriggerSetup(PFC_PWM_HW[idx], PFC_PWM_NUM[idx], CY_TCPWM_INPUT_TR_CAPTURE0, CY_TCPWM_INPUT_LEVEL, CY_TCPWM_INPUT_1); // DRIVERS-23378 workaround
    }

    Cy_TCPWM_Counter_Init(EXE_TIMER_HW, EXE_TIMER_NUM, &EXE_TIMER_config);              // Execution timer
}

void MCU_InitProtections()
{
    MCU_SetIgProtThld(params.pfc.nom.ig * PERC_TO_NORM(200.0f)); // the sw fault threshold is currently defined by PFC library as 150% of nominal peak value, the LV PFC board HW threshold is 10A 
}

RAMFUNC_BEGIN
void MCU_RunISR0()
{
    Cy_GPIO_Set(TEST_PIN0_PORT, TEST_PIN0_NUM);
    MCU_StartTimeCap(&hw.mcu.isr0_exe);

    Cy_TCPWM_ClearInterrupt(PFC_FAST_HW, PFC_FAST_NUM, PFC_FAST_config.interruptSources);

    MCU_ReadADCResults();

    for (uint8_t idx = 0U; idx < NOIP; ++idx)
    {
        sensor_iface.ig[idx].raw = hw.mcu.adc_scale.ig * (int16_t)hw.mcu.adc_results[ADC_IG + idx] - (ADC_OFFSET_IG/ADC_SCALE_IG);
    }
    sensor_iface.vg.raw = hw.mcu.adc_scale.vg * (int16_t)(hw.mcu.adc_results[ADC_VG]) - (ADC_OFFSET_VG/ADC_SCALE_VG);
    sensor_iface.vout.raw = hw.mcu.adc_scale.vout * (int16_t)hw.mcu.adc_results[ADC_VOUT] - (ADC_OFFSET_VOUT/ADC_SCALE_VOUT);
    sensor_iface.iout.raw = hw.mcu.adc_scale.iout * (int16_t)hw.mcu.adc_results[ADC_IOUT] - (ADC_OFFSET_IOUT/ADC_SCALE_IOUT);

    STATE_MACHINE_RunISR0();
    //Cy_SysLib_DelayUs(1);

    for (uint8_t idx = 0U; idx < NOIP; ++idx)
    {
        Cy_TCPWM_PWM_SetCompare0BufVal(PFC_PWM_HW[idx], PFC_PWM_NUM[idx], hw.mcu.pwm.duty_cycle_coeff * vars.d_cmd[idx]);
    }

    // TODO PWRSUITEFW-83
    Cy_GPIO_Write(PFC_LF_PWMH_PORT, PFC_LF_PWMH_NUM, vars.q_h);
    Cy_GPIO_Write(PFC_LF_PWML_PORT, PFC_LF_PWML_NUM, vars.q_l);
    MCU_SetAdcSamplingPoint(vars.q_cmd); // TODO PWRSUITEFW-86

    ProbeScope_Sampling();

    MCU_StopTimeCap(&hw.mcu.isr0_exe);
    Cy_GPIO_Clr(TEST_PIN0_PORT, TEST_PIN0_NUM);
}
RAMFUNC_END

void MCU_RunISR1()
{
    Cy_GPIO_Set(TEST_PIN1_PORT, TEST_PIN1_NUM);
    MCU_StartTimeCap(&hw.mcu.isr1_exe);

    Cy_TCPWM_ClearInterrupt(PFC_SLOW_HW, PFC_SLOW_NUM, PFC_SLOW_config.interruptSources);
    hw.mcu.isr1.count++;

    faults.flags.hw.oc_ig = !Cy_GPIO_Read(N_PFC_GK_PORT, N_PFC_GK_NUM);
    sensor_iface.digital.user_btn = !Cy_GPIO_Read(N_PFC_USR_BTTN_PORT, N_PFC_USR_BTTN_NUM);
    
    sensor_iface.cmd.raw = hw.mcu.adc_scale.pot * (int16_t)hw.mcu.adc_results[ADC_POT];
    sensor_iface.temp.raw = MCU_TempSensorCalc(hw.mcu.adc_scale.temp * (int16_t)hw.mcu.adc_results[ADC_TEMP]);
    
    STATE_MACHINE_RunISR1();
    //Cy_SysLib_DelayUs(1);

#if defined(PFC_FAULT_LED_PORT)
    Cy_GPIO_Write(PFC_FAULT_LED_PORT, PFC_FAULT_LED_NUM, (bool)(faults.flags_latched.all));
#elif defined(N_PFC_FAULT_LED_PORT)
	Cy_GPIO_Write(N_PFC_FAULT_LED_PORT, N_PFC_FAULT_LED_NUM, !((bool)(faults.flags_latched.all)));
#endif

    MCU_StopTimeCap(&hw.mcu.isr1_exe);
    MCU_ProcessTimeCapISR1(&hw.mcu.isr0_exe);
    MCU_ProcessTimeCapISR1(&hw.mcu.isr1_exe);
    Cy_GPIO_Clr(TEST_PIN1_PORT, TEST_PIN1_NUM);
}

void MCU_StartPeripherals()
{
    MCU_EnterCriticalSection(); // No ISRs beyond this point

    NVIC_EnableIRQ(hw.mcu.interrupt.nvic_isr0);
    NVIC_EnableIRQ(hw.mcu.interrupt.nvic_isr1);

    hw.mcu.isr1.count = 0U;
    hw.mcu.isr0.count = 0U;

    for (uint8_t idx = 0U; idx < NOIP; ++idx)
    {
        Cy_TCPWM_PWM_Enable(PFC_PWM_HW[idx], PFC_PWM_NUM[idx]);
    }

    Cy_TCPWM_Counter_Enable(PFC_FAST_HW, PFC_FAST_NUM);
    Cy_TCPWM_Counter_Enable(PFC_SLOW_HW, PFC_SLOW_NUM);

    Cy_TCPWM_TriggerStart_Single(PFC_FAST_HW, PFC_FAST_NUM);
    Cy_TCPWM_TriggerStart_Single(PFC_SLOW_HW, PFC_SLOW_NUM);
    Cy_TCPWM_TriggerStart_Single(PFC_PWM0_HW, PFC_PWM0_NUM); // Start the first instance of chained-starting NOIP number of PWMs

    Cy_TCPWM_Counter_Enable(EXE_TIMER_HW, EXE_TIMER_NUM);
    Cy_TCPWM_TriggerStart_Single(EXE_TIMER_HW, EXE_TIMER_NUM);

    MCU_ExitCriticalSection();
}

void MCU_StopPeripherals()
{
    MCU_EnterCriticalSection(); // No ISRs beyond this point

    Cy_TCPWM_Counter_Disable(EXE_TIMER_HW, EXE_TIMER_NUM);

    for (uint8_t idx = 0U; idx < NOIP; ++idx)
    {
        Cy_TCPWM_PWM_Disable(PFC_PWM_HW[idx], PFC_PWM_NUM[idx]);
    }
    Cy_TCPWM_Counter_Disable(PFC_FAST_HW, PFC_FAST_NUM);
    Cy_TCPWM_Counter_Disable(PFC_SLOW_HW, PFC_SLOW_NUM);

    NVIC_DisableIRQ(hw.mcu.interrupt.nvic_isr1);
    NVIC_DisableIRQ(hw.mcu.interrupt.nvic_isr0);

    MCU_ExitCriticalSection();
}

void MCU_EnterCriticalSection()
{
    hw.mcu.interrupt.state = Cy_SysLib_EnterCriticalSection();
}

void MCU_ExitCriticalSection()
{
    Cy_SysLib_ExitCriticalSection(hw.mcu.interrupt.state);
}

void MCU_GateDriverEnterHighZ()
{
    for (uint8_t idx = 0U; idx < NOIP; ++idx)
    {
        Cy_GPIO_SetHSIOM(PFC_HF_PWML_PORT[idx], PFC_HF_PWML_NUM[idx], HSIOM_SEL_GPIO);
        Cy_GPIO_Clr(PFC_HF_PWML_PORT[idx], PFC_HF_PWML_NUM[idx]);

        Cy_GPIO_SetHSIOM(PFC_HF_PWMH_PORT[idx], PFC_HF_PWMH_NUM[idx], HSIOM_SEL_GPIO);
        Cy_GPIO_Clr(PFC_HF_PWMH_PORT[idx], PFC_HF_PWMH_NUM[idx]);

        Cy_TrigMux_Connect(N_PFC_GK_digital_in_0_TRIGGER_IN & 0xFFFFFF00UL, PFC_PWM_KILL[idx], false, TRIGGER_TYPE_LEVEL); // Temporarily disable the kill trigger
    }
    Cy_GPIO_Clr(PFC_LF_PWMH_PORT, PFC_LF_PWMH_NUM);
    Cy_GPIO_Clr(PFC_LF_PWML_PORT, PFC_LF_PWML_NUM);
}

void MCU_GateDriverExitHighZ()
{
    for (uint8_t idx = 0U; idx < NOIP; ++idx)
    {
#if (GATE_KILL_EN)
        Cy_TrigMux_Connect(N_PFC_GK_digital_in_0_TRIGGER_IN, PFC_PWM_KILL[idx], true, TRIGGER_TYPE_LEVEL); // Invert the kill signal, PLATTOOLS-12848 workaround
#endif
        Cy_GPIO_SetHSIOM(PFC_HF_PWML_PORT[idx], PFC_HF_PWML_NUM[idx], PFC_HF_PWML_HSIOM[idx]);
        Cy_GPIO_SetHSIOM(PFC_HF_PWMH_PORT[idx], PFC_HF_PWMH_NUM[idx], PFC_HF_PWMH_HSIOM[idx]);
    }
}

void MCU_RelayOpen()
{
    Cy_GPIO_Clr(PFC_RELAY_PORT, PFC_RELAY_NUM);
}

void MCU_RelayClose()
{
    Cy_GPIO_Set(PFC_RELAY_PORT, PFC_RELAY_NUM);
}

void MCU_FaultResetEngage()
{
#if defined(APP_KIT_PSC3M5_CC1)    
    Cy_GPIO_Clr(OCD_RESET_PORT, OCD_RESET_PIN);
#endif //APP_KIT_PSC3M5_CC1
}

void MCU_FaultResetRelease()
{
#if defined(APP_KIT_PSC3M5_CC1)
    Cy_GPIO_Set(OCD_RESET_PORT, OCD_RESET_PIN);
#endif //APP_KIT_PSC3M5_CC1
}

const uint8_t *Em_Eeprom_Storage = (uint8_t *)(CY_FLASH_BASE + CY_FLASH_SIZE - srss_0_eeprom_0_PHYSICAL_SIZE);

void MCU_FlashInit()
{
    // EEPROM Emulator
    hw.mcu.eeprom.config.eepromSize = srss_0_eeprom_0_SIZE,
    hw.mcu.eeprom.config.simpleMode = srss_0_eeprom_0_SIMPLEMODE,
    hw.mcu.eeprom.config.wearLevelingFactor = srss_0_eeprom_0_WEARLEVELING_FACTOR,
    hw.mcu.eeprom.config.redundantCopy = srss_0_eeprom_0_REDUNDANT_COPY,
    hw.mcu.eeprom.config.blockingWrite = srss_0_eeprom_0_BLOCKINGMODE,
    hw.mcu.eeprom.config.userFlashStartAddr = (uint32_t)&(Em_Eeprom_Storage[0U]),

    hw.mcu.eeprom.status = Cy_Em_EEPROM_Init(&hw.mcu.eeprom.config, &hw.mcu.eeprom.context);
    hw.mcu.eeprom.init_done = true;
}

bool MCU_FlashWriteParams(PARAMS_t* ram_data)
{
    if(!hw.mcu.eeprom.init_done)
    {
        MCU_FlashInit();
    }

    if (CY_EM_EEPROM_SUCCESS == hw.mcu.eeprom.status)
    {
    	hw.mcu.eeprom.status = Cy_Em_EEPROM_Write(0U, ram_data, sizeof(PARAMS_t), &hw.mcu.eeprom.context);
    }

    return (CY_EM_EEPROM_SUCCESS == hw.mcu.eeprom.status);
}

bool MCU_FlashReadParams(PARAMS_ID_t id, PARAMS_t* ram_data)
{
    bool rslt = false;

    if(!hw.mcu.eeprom.init_done)
    {
        MCU_FlashInit();
    }

    if (CY_EM_EEPROM_SUCCESS == hw.mcu.eeprom.status)
    {
		hw.mcu.eeprom.status = Cy_Em_EEPROM_Read(0UL, ram_data, sizeof(PARAMS_t), &hw.mcu.eeprom.context);

		if (CY_EM_EEPROM_SUCCESS == hw.mcu.eeprom.status)
		{
			rslt = (ram_data->id.code == id.code) && (ram_data->id.build_config == id.build_config) && (ram_data->id.ver == id.ver);
		}
    }

    return rslt;
}

RAMFUNC_BEGIN
void MCU_StartTimeCap(MCU_TIME_CAP_t* time_cap)
{
    time_cap->start = (int32_t)(Cy_TCPWM_Counter_GetCounter(EXE_TIMER_HW, EXE_TIMER_NUM));
}
RAMFUNC_END

RAMFUNC_BEGIN
void MCU_StopTimeCap(MCU_TIME_CAP_t* time_cap)
{
    // Over flow and roll-over is OK as long as int32_t is used for 32bit timer/counters
    time_cap->stop = (int32_t)(Cy_TCPWM_Counter_GetCounter(EXE_TIMER_HW, EXE_TIMER_NUM));
    time_cap->duration_ticks = time_cap->stop - time_cap->start;
}
RAMFUNC_END

void MCU_ProcessTimeCapISR1(MCU_TIME_CAP_t* time_cap)
{
    time_cap->duration_sec = ((float32_t)(time_cap->duration_ticks)) * (time_cap->sec_per_tick);
    time_cap->util = time_cap->duration_sec * time_cap->inv_max_time;
}
