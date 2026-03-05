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

#include "HardwareConfig.h"
#include "AppConfig.h"
#include "Params.h"

void APP_PARAMS_Init()
{
	params_fcn.InitManual = APP_PARAMS_InitManual; // application
	params_fcn.InitAutoCalc = PARAMS_InitAutoCalc; // library
	params_fcn.InitOverWrite = APP_PARAMS_InitOverWrite; // application
}

void APP_PARAMS_InitManual()
{
	// PFC Parameters:
    // -> nominal ratings
    // 300V-600V output voltage for 120Vrms-240Vrms mains voltage at 50Hz-60Hz
    params.pfc.nom.type = Single_Phase_Mains_Totem_Pole;   // [#]
    params.pfc.nom.vout = PFC_NOM_VOUT;     // [V], dc
    params.pfc.nom.pin = PFC_NOM_PIN;       // [W], dc
    params.pfc.nom.vg = RMS_TO_PK(PFC_NOM_VGRMS);   // [V], peak
    params.pfc.nom.fg = PFC_NOM_FG;         // [Hz], dc
    // -> circuit parameters
    params.pfc.circuit.r = PFC_CIRCUIT_R;   // [Ohm]
    params.pfc.circuit.L = PFC_CIRCUIT_L;   // [H]
    params.pfc.circuit.C = PFC_CIRCUIT_C;   // [F]

    // System Parameters:
    // -> command
    params.sys.cmd.source = Internal;
    params.sys.cmd.vout = PFC_NOM_VOUT;     // [V]
    params.sys.cmd.pin = PFC_NOM_PIN;       // [W]
    // -> rate limiter
    params.sys.rate_lim.vout_cmd = (params.sys.cmd.vout - params.pfc.nom.vg) / 0.250f;  // [V/sec]
    params.sys.rate_lim.pin_cmd = params.sys.cmd.pin * 80.0f;   // [W/sec]
    // -> sampling
    params.sys.samp.fpwm_fs0_ratio = 2U; // []
    params.sys.samp.fs0 = 50.0E3f;      // [Hz]
    params.sys.samp.fs0_fs1_ratio = 10U; // []

    // Filter Parameters:
	params.filt.wp_in[0] = HZ_TO_RADSEC(params.pfc.nom.fg * PERC_TO_NORM(10.0f)); // [Ra/sec]
	params.filt.wp_in[1] = HZ_TO_RADSEC(params.pfc.nom.fg * PERC_TO_NORM(10.0f)); // [Ra/sec]
	params.filt.wp_out[0] = HZ_TO_RADSEC(2.0f * params.pfc.nom.fg * PERC_TO_NORM(30.0f)); // [Ra/sec]
	params.filt.wp_out[1] = HZ_TO_RADSEC(2.0f * params.pfc.nom.fg * PERC_TO_NORM(30.0f)); // [Ra/sec]    
#if defined(CTRL_METHOD_RFC)
    // --> phase lock loop
    params.filt.pll.w0 = HZ_TO_RADSEC(30.0f);       // [Ra/sec]
#endif

    // Control Parameters:
    // --> general
    params.ctrl.id.mode = Voltage_Mode;                     // []
    params.ctrl.startup.pass_rect_time = PASS_RECT_TIME;    // [sec]
    // --> output voltage controller, vout >> pow
    params.ctrl.vout.bw = HZ_TO_RADSEC(15.0f);       // [Ra/sec], TBD: RFC needs higher Vg to stabilize
    // --> current controller, ig >> vs
#if defined (CTRL_METHOD_ACC)
    params.ctrl.curr.bw = HZ_TO_RADSEC(8000.0f);    // [Ra/sec]
#elif defined(CTRL_METHOD_RFC)
    params.ctrl.curr.bw = (params.pfc.nom.type == Three_Phase_Mains_Six_Switch) ? HZ_TO_RADSEC(2000.0f) : HZ_TO_RADSEC(200.0f); // [Ra/sec]
#endif
    // --> system identification (bode plot extraction)
    params.ctrl.sys_id.en = false;
    params.ctrl.sys_id.iterations = 4;              // []
    params.ctrl.sys_id.smooth_factor = 2;           // []
    params.ctrl.sys_id.vout_cmd = PFC_NOM_VOUT * PERC_TO_NORM(90.0f);                       // [V]
    params.ctrl.sys_id.curr_loop.f_prbs = 1000.0f;                                          // [Hz]
    params.ctrl.sys_id.curr_loop.v_prbs = RMS_TO_PK(PFC_NOM_VGRMS) * PERC_TO_NORM(0.5f);    // [V]
    params.ctrl.sys_id.volt_loop.f_prbs = 200.0f;                                           // [Hz]
    params.ctrl.sys_id.volt_loop.p_prbs = PFC_NOM_PIN * PERC_TO_NORM(20.0f);                // [W]
}

void APP_PARAMS_InitOverWrite()
{
#if defined (CTRL_METHOD_RFC)
	// Example: fine tuning {kp,ki}s using Ziegler–Nichols method
	params.filt.pll.kp = 50.0f;
	params.filt.pll.ki = 1000.0f;
	params.ctrl.vout.kp = 20.0f;
	params.ctrl.vout.ki = 100.0f;
#endif
}
