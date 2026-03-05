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

/**
 * \addtogroup group_pfc_cfg
 * \{ 
 * \defgroup group_pfc_cfg_hw Hardware Parameters
 *  \{
 *   <!-- \defgroup group_pfc_cfg_hw_brd External Board Parameters -->
 *  \}
 * \defgroup group_pfc_hw_cfg_intrlvd Interleaved Arms Configuration
 * \}
 */

#pragma once

#include "cybsp.h"
#include "stdio.h"
#include "cy_pdl.h"

//The control card KIT_PSC3M5_CC1 works with power board KIT_PSC3_PFC1
#define PARAMS_LOAD_FLASH	(false)		// default: true
 // - true : Parameters are loaded from flash first. If they are valid, they are used directly, if not, they are loaded from code.
 // - false: Parameters are always loaded from code.

/** 
 * \addtogroup group_pfc_hw_cfg_intrlvd
 * \{
 */
#define NOIC                (2U)        /**< Number of FW Independent Current Control Loops */
#define NOIP                (2U)        /**< Number of HW Interleaved Phases */
/** \} */

// Low Voltage Ratings .............................
// Power:   64W
// Input:   24Vrms = 34Vpk, 2.66Arms = 3.76Apk
// Output:  40Vdc, 1.6Adc @ Rload = 25 Ohm

/** \addtogroup group_pfc_cfg_hw
 *  \{
 */
#define PFC_NOM_VOUT        (40.0f)                   /**< Nominal output voltage [V], might be decreased when input power exceeds the limit */
#define PFC_NOM_PIN         (64.0f)                   /**< Input power consumption limit [W], might need to be adjusted for a particular load */
#define PFC_NOM_VGRMS       (24.0f)                   /**< Nominal input voltage [Vrms] */
#define PFC_NOM_FG          (50.0f)                   /**< Nominal input frequency [Hz] */

#define PFC_CIRCUIT_R       (2.8E-3f/2.0f)            /**< Inductor resistance [Ohm] */
#define PFC_CIRCUIT_L       (140.0E-6f/2.0F)          /**< Inductor inductance [H] */
#define PFC_CIRCUIT_C       (1000.0E-6f*4.0F)         /**< Output capacitance [F] */
/** \cond */
#define ADC_VREF_GAIN		((3.3f)/(3.3f))           /**< Voltage-reference buffer gain (e.g. scaling 5.0V down to 3.3V)  [V/V] */
/** \endcond */
#define ADC_SCALE_IG        (230.0E-3f)	              /**< Grid current scale [V/A], might need to be adjusted for a particular power board */
#define ADC_OFFSET_IG       (1.525f)                  /**< Grid current offset [V], might need to be adjusted for a particular power board */
#define ADC_SCALE_IOUT      (230.0E-3f)               /**< Output current scale [V/A], might need to be adjusted for a particular power board */
#define ADC_OFFSET_IOUT     (1.525f)                  /**< Output current offset [V], might need to be adjusted for a particular power board */
#define ADC_SCALE_TEMP      (1.0f)                    /**< Temperature scale [V/C], might need to be adjusted for a particular power board */
#define ADC_OFFSET_TEMP     (-25.0f)                  /**< Temperature offset [V], might need to be adjusted for a particular power board */
#define ADC_SCALE_VOUT      ((6.6f)/(6.6f+101.0f))    /**< Output voltage scale [V/V] = [Ohm/Ohm], might need to be adjusted for a particular power board */
#define ADC_OFFSET_VOUT     (0.0f)                    /**< Output voltage offset [V], might need to be adjusted for a particular power board */
#define ADC_SCALE_VG        (3.9f/100.0f)             /**< Grid voltage scale [V/V] = [Ohm/Ohm], might need to be adjusted for a particular power board */
#define ADC_OFFSET_VG       (3.3f/2.0f)               /**< Grid voltage offset [V], might need to be adjusted for a particular power board */

#define PFC_IGX_SENS_MAX    (4.7f)                    /**< [A], a little bit less than the actual Ig current sensor limit, to make the HW limit detection workable and guaranteed */
#define PFC_IGT_SENS_MAX    (PFC_IGX_SENS_MAX * NOIP) /**< Ig total current sensing limit */
/** \} */

#define ACTIVE_TEMP_SENSOR  (false)                 // Temperature sensor type
#define GATE_KILL_EN        (true)                  // Kill PWM(s) when OCD signal is low

#define PASS_RECT_TIME      (0.5f)                  // Initial passive rectification time before starting active PFC [sec]

#define KIT_ID				(0x0080U)	            // For GUI's recognition of HW

#define PFC_IL1_CHAN_MSK    (1UL << PFC_IL1_CHAN_IDX)
#define PFC_IL2_CHAN_MSK    (1UL << PFC_IL2_CHAN_IDX)
#define PFC_IL_CHAN_MSK     (PFC_IL1_CHAN_MSK | PFC_IL2_CHAN_MSK)

extern TCPWM_Type*                      PFC_PWM_HW[NOIP];
extern uint32_t                         PFC_PWM_NUM[NOIP];
extern const cy_stc_tcpwm_pwm_config_t* PFC_PWM_Config[NOIP];
extern uint32_t                         PFC_PWM_KILL[NOIP];

extern GPIO_PRT_Type*   PFC_HF_PWMH_PORT[NOIP];
extern GPIO_PRT_Type*   PFC_HF_PWML_PORT[NOIP];
extern uint32_t         PFC_HF_PWMH_NUM[NOIP];
extern uint32_t         PFC_HF_PWML_NUM[NOIP];
extern en_hsiom_sel_t   PFC_HF_PWMH_HSIOM[NOIP];
extern en_hsiom_sel_t   PFC_HF_PWML_HSIOM[NOIP];

void MCU_ReadADCResults();

static inline void MCU_SetAdcSamplingPoint(bool polarity)
{
    for (uint8_t idx = 0U; idx < NOIP; ++idx)
    {
         TCPWM_GRP_CNT_TR_OUT_SEL(PFC_PWM_HW[idx], TCPWM_GRP_CNT_GET_GRP(PFC_PWM_NUM[idx]), PFC_PWM_NUM[idx]) =
                         _VAL2FLD(TCPWM_GRP_CNT_V2_TR_OUT_SEL_OUT0, CY_TCPWM_CNT_TRIGGER_ON_DISABLED) |
                         _VAL2FLD(TCPWM_GRP_CNT_V2_TR_OUT_SEL_OUT1, (polarity ? CY_TCPWM_CNT_TRIGGER_ON_OVERFLOW : CY_TCPWM_CNT_TRIGGER_ON_UNDEFLOW));
    }
}

/** 
 * \addtogroup group_pfc_hw_cfg_prot
 * \{
 */
/** Sets the input/grid over-current protection threshold
 *
 * Since the grid current is alternative, this function applies both forward and
 * backward direction (high/low in terms of SAR Limit block) over-current protection thresholds.
 *
 * \note if a few interleaved phases are used, the total Ig current value is
 * distributed across all the interleaved current sensing ADC channels within this function
 *
 * @param[in] ig_thld - the total Ig over-current protection threshold, in Amperes,
 *                      range: 0... \ref PFC_IGT_SENS_MAX
 */
void MCU_SetIgProtThld(float32_t ig_thld);
/** \} */
