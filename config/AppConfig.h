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
 * \defgroup group_pfc_cfg PFC Parameters
 * \{
 * \section param_types Parameter Types
 * 
 * \verbatim
 * PARAMETER TYPES
 * |
 * |-- Hardware Parameters
 * |   |-- Can be changed at pre-compile time but not at runtime
 * |   |-- They are defined as pre-compile macros
 * |   '-- Macro definitions are in HardwareConfig.h
 * |
 * '-- Software Parameters
 *     |-- Can be changed at both pre-compile time and runtime (by GUI)
 *     |-- They are defined as memory structures
 *     '-- There are two types of SW parameters:
 *         |-- Manual parameters (user-entered, often in AppConfig.c)
 *         '-- Auto-calculated parameters (library-generated)
 * 
 * Sequence: Manual Parameters (App) -> Auto-calculations (Lib) -> Overwrites (App)
 * \endverbatim
 * \}
 **/

#pragma once

void APP_PARAMS_Init();
void APP_PARAMS_InitManual();		// Use this function to enter manual parameters for the application
void APP_PARAMS_InitOverWrite();	// Use this function to overwrite any of the auto-calculated parameters by the library
