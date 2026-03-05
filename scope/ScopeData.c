/******************************************************************************
* File Name:   ScopeData.c
*
* Description: The oscilloscope data management.
*
* Related Document:
*
*******************************************************************************
* Copyright 2026, Cypress Semiconductor Corporation (an Infineon company) or
* an affiliate of Cypress Semiconductor Corporation.  All rights reserved.
*
* This software, including source code, documentation and related
* materials ("Software") is owned by Cypress Semiconductor Corporation
* or one of its affiliates ("Cypress") and is protected by and subject to
* worldwide patent protection (United States and foreign),
* United States copyright laws and international treaty provisions.
* Therefore, you may use this Software only as provided in the license
* agreement accompanying the software package from which you
* obtained this Software ("EULA").
* If no EULA applies, Cypress hereby grants you a personal, non-exclusive,
* non-transferable license to copy, modify, and compile the Software
* source code solely for use in connection with Cypress's
* integrated circuit products.  Any reproduction, modification, translation,
* compilation, or representation of this Software except as specified
* above is prohibited without the express written permission of Cypress.
*
* Disclaimer: THIS SOFTWARE IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND,
* EXPRESS OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, NONINFRINGEMENT, IMPLIED
* WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE. Cypress
* reserves the right to make changes to the Software without notice. Cypress
* does not assume any liability arising out of the application or use of the
* Software or any product or circuit described in the Software. Cypress does
* not authorize its products for use in any products where a malfunction or
* failure of the Cypress product may reasonably be expected to result in
* significant property damage, injury or death ("High Risk Product"). By
* including Cypress's product in a High Risk Product, the manufacturer
* of such system or application assumes all risk of such use and in doing
* so agrees to indemnify Cypress against all liability.
*******************************************************************************/

/*******************************************************************************
*       INCLUDES
*******************************************************************************/
#include "ScopeData.h"
#include "probe_scope.h"
#include "CtrlVars.h"


/*******************************************************************************
*       PRIVATE MACROS
*******************************************************************************/


/*******************************************************************************
*       PRIVATE TYPEDEFS
*******************************************************************************/


/*******************************************************************************
*       PRIVATE FUNCTION PROTOTYPES
*******************************************************************************/
// Register the variables
static bool ScopeData_RegisterVariables(const SCOPEDATA_t* registry);


/*******************************************************************************
*       STATIC VARIABLES
*******************************************************************************/
// List of variables
static const SCOPEDATA_VAR_t list[] = {
    {"Vout_fb    ", (uint8_t*)&vars.vout_fb     , PROBE_SCOPE_FP32},
    {"Iout_fb    ", (uint8_t*)&vars.iout_fb     , PROBE_SCOPE_FP32},
    {"Pin_fb     ", (uint8_t*)&vars.pin_fb      , PROBE_SCOPE_FP32},
#if defined(CTRL_METHOD_RFC)
    {"Ig_U_fb_0  ", (uint8_t*)&vars.ig_uvw_fb[0].u    , PROBE_SCOPE_FP32},
    {"Ig_V_fb_0  ", (uint8_t*)&vars.ig_uvw_fb[0].v    , PROBE_SCOPE_FP32},
    {"Ig_W_fb_0  ", (uint8_t*)&vars.ig_uvw_fb[0].w    , PROBE_SCOPE_FP32},
    {"Ig_U_fb_1  ", (uint8_t*)&vars.ig_uvw_fb[1].u    , PROBE_SCOPE_FP32},
    {"Ig_V_fb_1  ", (uint8_t*)&vars.ig_uvw_fb[1].v    , PROBE_SCOPE_FP32},
    {"Ig_W_fb_1  ", (uint8_t*)&vars.ig_uvw_fb[1].w    , PROBE_SCOPE_FP32},
    {"Ig_a_fb_0  ", (uint8_t*)&vars.ig_ab_fb[0].alpha , PROBE_SCOPE_FP32},
    {"Ig_b_fb_0  ", (uint8_t*)&vars.ig_ab_fb[0].beta , PROBE_SCOPE_FP32},
    {"Ig_a_fb_1  ", (uint8_t*)&vars.ig_ab_fb[1].alpha, PROBE_SCOPE_FP32},
    {"Ig_b_fb_1  ", (uint8_t*)&vars.ig_ab_fb[1].beta , PROBE_SCOPE_FP32},
    {"Ig_Q_fb_0  ", (uint8_t*)&vars.ig_qd_fb[0].q    , PROBE_SCOPE_FP32},
    {"Ig_D_fb_0  ", (uint8_t*)&vars.ig_qd_fb[0].d    , PROBE_SCOPE_FP32},
    {"Ig_Q_fb_1  ", (uint8_t*)&vars.ig_qd_fb[1].q    , PROBE_SCOPE_FP32},
    {"Ig_D_fb_1  ", (uint8_t*)&vars.ig_qd_fb[1].d    , PROBE_SCOPE_FP32},
    {"Vg_U_n_fb  ", (uint8_t*)&vars.vg_uvw_n_fb.u    , PROBE_SCOPE_FP32},
    {"Vg_V_n_fb  ", (uint8_t*)&vars.vg_uvw_n_fb.v    , PROBE_SCOPE_FP32},
    {"Vg_W_n_fb  ", (uint8_t*)&vars.vg_uvw_n_fb.w    , PROBE_SCOPE_FP32},
    {"Vg_a_fb    ", (uint8_t*)&vars.vg_ab_fb.alpha   , PROBE_SCOPE_FP32},
    {"Vg_b_fb    ", (uint8_t*)&vars.vg_ab_fb.beta    , PROBE_SCOPE_FP32},
#endif
    {"Ig_ph_fb_0 ", (uint8_t*)&vars.ig_fb[0]    , PROBE_SCOPE_FP32},
    {"Ig_ph_fb_1 ", (uint8_t*)&vars.ig_fb[1]    , PROBE_SCOPE_FP32},
    {"Ig_tot_fb  ", (uint8_t*)&vars.ig_tot_fb   , PROBE_SCOPE_FP32},
    {"Vg_fb      ", (uint8_t*)&vars.vg_fb       , PROBE_SCOPE_FP32},
    {"Temp_fb    ", (uint8_t*)&vars.temp_fb     , PROBE_SCOPE_FP32},

    {"Vout_flt   ", (uint8_t*)&vars.vout_filt   , PROBE_SCOPE_FP32},
    {"Iout_flt   ", (uint8_t*)&vars.iout_filt   , PROBE_SCOPE_FP32},
    {"Pin_flt    ", (uint8_t*)&vars.pin_filt    , PROBE_SCOPE_FP32},

    {"Cmd_ext    ", (uint8_t*)&vars.cmd_ext     , PROBE_SCOPE_FP32},
    {"Cmd_int    ", (uint8_t*)&vars.cmd_int     , PROBE_SCOPE_FP32},
    {"Cmd_final  ", (uint8_t*)&vars.cmd_final   , PROBE_SCOPE_FP32},
    {"Vo_cmd_ext ", (uint8_t*)&vars.vout_cmd_ext, PROBE_SCOPE_FP32},
    {"Vo_cmd_int ", (uint8_t*)&vars.vout_cmd_int, PROBE_SCOPE_FP32},
    {"Pin_cmd_ext", (uint8_t*)&vars.pin_cmd_ext , PROBE_SCOPE_FP32},
    {"Pin_cmd_vlt", (uint8_t*)&vars.pin_cmd_volt, PROBE_SCOPE_FP32},
    {"Pin_cmd_int", (uint8_t*)&vars.pin_cmd_int , PROBE_SCOPE_FP32},
#if defined(CTRL_METHOD_ACC)
    {"Ig_cmd_pow ", (uint8_t*)&vars.ig_cmd_pow  , PROBE_SCOPE_FP32},
    {"Ig_cmd_int ", (uint8_t*)&vars.ig_cmd_int  , PROBE_SCOPE_FP32},
    {"Ig_cmd_ph  ", (uint8_t*)&vars.ig_cmd_ph   , PROBE_SCOPE_FP32},
#elif defined(CTRL_METHOD_RFC)
    {"Ig_Q_cmdpow", (uint8_t*)&vars.ig_qd_cmd_pow.q   , PROBE_SCOPE_FP32},
    {"Ig_D_cmdpow", (uint8_t*)&vars.ig_qd_cmd_pow.d   , PROBE_SCOPE_FP32},
    {"Ig_Q_cmdint", (uint8_t*)&vars.ig_qd_cmd_int.q   , PROBE_SCOPE_FP32},
    {"Ig_D_cmdint", (uint8_t*)&vars.ig_qd_cmd_int.q   , PROBE_SCOPE_FP32},
    {"Ig_Q_cmd_ph", (uint8_t*)&vars.ig_qd_cmd_ph.q    , PROBE_SCOPE_FP32},
    {"Ig_D_cmd_ph", (uint8_t*)&vars.ig_qd_cmd_ph.d    , PROBE_SCOPE_FP32},
    {"Vs_Q_cmd_0 ", (uint8_t*)&vars.vs_qd_cmd[0].q    , PROBE_SCOPE_FP32},
    {"Vs_D_cmd_0 ", (uint8_t*)&vars.vs_qd_cmd[0].d    , PROBE_SCOPE_FP32},
    {"Vs_Q_cmd_1 ", (uint8_t*)&vars.vs_qd_cmd[1].q    , PROBE_SCOPE_FP32},
    {"Vs_D_cmd_1 ", (uint8_t*)&vars.vs_qd_cmd[1].d    , PROBE_SCOPE_FP32},
    {"Vs_a_cmd_0 ", (uint8_t*)&vars.vs_ab_cmd[0].alpha, PROBE_SCOPE_FP32},
    {"Vs_b_cmd_0 ", (uint8_t*)&vars.vs_ab_cmd[0].beta , PROBE_SCOPE_FP32},
    {"Vs_a_cmd_1 ", (uint8_t*)&vars.vs_ab_cmd[1].alpha, PROBE_SCOPE_FP32},
    {"Vs_b_cmd_1 ", (uint8_t*)&vars.vs_ab_cmd[1].beta , PROBE_SCOPE_FP32},
    {"Vs_U_ncmd_0", (uint8_t*)&vars.vs_uvw_n_cmd[0].u , PROBE_SCOPE_FP32},
    {"Vs_V_ncmd_0", (uint8_t*)&vars.vs_uvw_n_cmd[0].v , PROBE_SCOPE_FP32},
    {"Vs_W_ncmd_0", (uint8_t*)&vars.vs_uvw_n_cmd[0].w , PROBE_SCOPE_FP32},
    {"Vs_U_ncmd_1", (uint8_t*)&vars.vs_uvw_n_cmd[1].u , PROBE_SCOPE_FP32},
    {"Vs_V_ncmd_1", (uint8_t*)&vars.vs_uvw_n_cmd[1].v , PROBE_SCOPE_FP32},
    {"Vs_W_ncmd_1", (uint8_t*)&vars.vs_uvw_n_cmd[1].w , PROBE_SCOPE_FP32},
    {"d_u_cmd_0  ", (uint8_t*)&vars.d_uvw_cmd[0].u    , PROBE_SCOPE_FP32},
    {"d_v_cmd_0  ", (uint8_t*)&vars.d_uvw_cmd[0].v    , PROBE_SCOPE_FP32},
    {"d_w_cmd_0  ", (uint8_t*)&vars.d_uvw_cmd[0].w    , PROBE_SCOPE_FP32},
    {"d_u_cmd_1  ", (uint8_t*)&vars.d_uvw_cmd[1].u    , PROBE_SCOPE_FP32},
    {"d_v_cmd_1  ", (uint8_t*)&vars.d_uvw_cmd[1].v    , PROBE_SCOPE_FP32},
    {"d_w_cmd_1  ", (uint8_t*)&vars.d_uvw_cmd[1].w    , PROBE_SCOPE_FP32},
#endif
    {"Vs_cmd_0   ", (uint8_t*)&vars.vs_cmd[0] , PROBE_SCOPE_FP32},
    {"Vs_cmd_1   ", (uint8_t*)&vars.vs_cmd[1] , PROBE_SCOPE_FP32},
    {"d_cmd_0    ", (uint8_t*)&vars.d_cmd[0]  , PROBE_SCOPE_FP32},
    {"d_cmd_1    ", (uint8_t*)&vars.d_cmd[1]  , PROBE_SCOPE_FP32},
#if defined(CTRL_METHOD_RFC)
    {"Wg         ", (uint8_t*)&vars.wg     , PROBE_SCOPE_FP32},
    {"Theta      ", (uint8_t*)&vars.theta  , PROBE_SCOPE_FP32},
#endif
    {"Vg_rms     ", (uint8_t*)&vars.vg_rms  , PROBE_SCOPE_FP32},
    // Add more variables as needed
};

static const SCOPEDATA_t registry = {
    .var_count = sizeof(list) / sizeof(SCOPEDATA_VAR_t),
    .var_list = list
};


/*******************************************************************************
*       EXPORTED VARIABLES
*******************************************************************************/
// Global pointer to variable registry
const SCOPEDATA_t* scope_data_reg_handler = NULL;

/*******************************************************************************
*       PRIVATE FUNCTIONS
*******************************************************************************/
/************************************************************
* Function Name: ScopeData_RegisterVariables
*************************************************************
* Summary: Register the variables available for oscilloscope monitoring
*
* Parameters: registry - Pointer to variable registry structure
* Returns: void
************************************************************/
static bool ScopeData_RegisterVariables(const SCOPEDATA_t* registry)
{
    bool status = true;
    uint8_t i;
    
    // Validate input parameters
    if (registry == NULL)
    {
        status = false;  // Invalid registry pointer
    }

#if (SCOPEDATA_VAR_COUNT_MAX < 255U)
    if (registry->var_count > SCOPEDATA_VAR_COUNT_MAX)
    {
        status = false;  // Too many variables
    }
#endif //SCOPEDATA_VAR_COUNT_MAX

    if (registry->var_list == NULL && registry->var_count > 0)
    {
        status = false;  // Invalid variable array pointer
    }
    
    // Validate each variable in the registry
    for (i = 0; i < registry->var_count; i++)
    {
        const SCOPEDATA_VAR_t* var = &registry->var_list[i];

        // Check for valid data address
        if (var->data_addr == NULL)
        {
            status = false;  // Invalid variable address
        }
        
        // // Validate data type
        // if (var->DataType > SWSCOPE_FP32) {
        //     status = false;  // Invalid data type
        // }
        
        // Variable name validation (should be null-terminated within 12 chars)
        // For fixed-length names, only check the last character for null-termination
        if (var->name[SCOPEDATA_VAR_NAME_LEN - 1] != '\0')
        {
            status = false;  // Variable name not null-terminated
        }
    }
    
    // All validations passed - store the registry pointer
    scope_data_reg_handler = registry;

    return status;
}


/*******************************************************************************
*       EXPORTED FUNCTIONS
*******************************************************************************/
/************************************************************
* Function Name: ScopeData_GetVarCount
*************************************************************
* Summary: Get the number of registered variables
*
* Parameters: none
* Returns: Number of variables (0-255)
************************************************************/
uint8_t ScopeData_GetVarCount(void)
{
    uint8_t count = 0;

    if (NULL != scope_data_reg_handler)
    {
        count = scope_data_reg_handler->var_count;
    }

    return count;
}

/************************************************************
* Function Name: ScopeData_GetVarRec
*************************************************************
* Summary: Get variable record address by index
*
* Parameters: index - Variable index (0-254)
* Returns: Pointer to variable record or NULL if invalid
************************************************************/
const SCOPEDATA_VAR_t* ScopeData_GetVarRec(uint8_t index)
{
    const SCOPEDATA_VAR_t* var_rec_p = NULL;

    if ((NULL != scope_data_reg_handler) && (index < scope_data_reg_handler->var_count))
    {
        var_rec_p = &scope_data_reg_handler->var_list[index];
    }

    return var_rec_p;
}

/************************************************************
* Function Name: ScopeData_Init
*************************************************************
* Summary: Initialize The Scope Data
*
* Parameters: void
* Returns: void
************************************************************/
void ScopeData_Init(void)
{
    // Register variables
    ScopeData_RegisterVariables(&registry);
}

