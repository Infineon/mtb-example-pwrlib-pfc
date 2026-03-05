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
#include "stdlib.h"

#if (!ACTIVE_TEMP_SENSOR)
TEMP_SENS_LUT_t   Temp_Sens_LUT   =
{
    .step = 1.0f / (TEMP_SENS_LUT_WIDTH + 1.0f),    // [%], normalized voltage wrt Vcc
    .step_inv = (TEMP_SENS_LUT_WIDTH + 1.0f),       // [1/%], inverse normalized voltage
    .val = {176.3f, 135.8f, 113.9f, 98.77f, 86.96f, 77.08f, 68.4f, 60.48f, 53.03f, 45.8f, 38.58f, 31.15f, 23.2f, 14.24f, 3.279f, -12.59f} // [degree C]
};
#endif

void MCU_ReadADCResults() // TODO PWRSUITEFW-82
{
    hw.mcu.adc_results[ADC_IG + 0U] = *PFC_IL1_RSLT_PTR;
    hw.mcu.adc_results[ADC_IG + 1U] = *PFC_IL2_RSLT_PTR;
    hw.mcu.adc_results[ADC_POT]  = *PFC_POT_RSLT_PTR;
    hw.mcu.adc_results[ADC_VG]      = *PFC_VAC_RSLT_PTR;
    hw.mcu.adc_results[ADC_VOUT]    = *PFC_VOUT_RSLT_PTR;
    hw.mcu.adc_results[ADC_IOUT]    = *PFC_IOUT_RSLT_PTR;
    hw.mcu.adc_results[ADC_TEMP]    = *PFC_TEMP_RSLT_PTR;
}

TCPWM_Type*  PFC_PWM_HW[NOIP]                           = {PFC_PWM0_HW,     PFC_PWM1_HW};
uint32_t     PFC_PWM_NUM[NOIP]                          = {PFC_PWM0_NUM,    PFC_PWM1_NUM};
const cy_stc_tcpwm_pwm_config_t* PFC_PWM_Config[NOIP]   = {&PFC_PWM0_config, &PFC_PWM1_config};
uint32_t     PFC_PWM_KILL[NOIP]                         = {PFC_PWM0_stop_0_TRIGGER_OUT, PFC_PWM1_stop_0_TRIGGER_OUT};

GPIO_PRT_Type*   PFC_HF_PWMH_PORT[NOIP]  = {PFC_HF_PWMH_0_PORT, PFC_HF_PWMH_1_PORT};
GPIO_PRT_Type*   PFC_HF_PWML_PORT[NOIP]  = {PFC_HF_PWML_0_PORT, PFC_HF_PWML_1_PORT};
uint32_t         PFC_HF_PWMH_NUM[NOIP]   = {PFC_HF_PWMH_0_NUM, PFC_HF_PWMH_1_NUM};
uint32_t         PFC_HF_PWML_NUM[NOIP]   = {PFC_HF_PWML_0_NUM, PFC_HF_PWML_1_NUM};
en_hsiom_sel_t   PFC_HF_PWMH_HSIOM[NOIP] = {PFC_HF_PWMH_0_HSIOM, PFC_HF_PWMH_1_HSIOM};
en_hsiom_sel_t   PFC_HF_PWML_HSIOM[NOIP] = {PFC_HF_PWML_0_HSIOM, PFC_HF_PWML_1_HSIOM};

#define ONE_OVER_NOIP   (1.0f / NOIP)

void MCU_SetIgProtThld(float32_t ig_thld)
{
    ig_thld = MIN(ig_thld, PFC_IGT_SENS_MAX);
    ig_thld *= ONE_OVER_NOIP;
    HPPASS_SAR_LIMIT_HIGH(HPPASS_BASE, PFC_OC_LIM_IDX) = (uint32_t)((ADC_OFFSET_IG/ADC_SCALE_IG + ig_thld) / hw.mcu.adc_scale.ig);
    HPPASS_SAR_LIMIT_LOW(HPPASS_BASE, PFC_OC_LIM_IDX) = (uint32_t)((ADC_OFFSET_IG/ADC_SCALE_IG - ig_thld) / hw.mcu.adc_scale.ig);
}
