/******************************************************************************
* File Name:   ScopeData.h
*
* Description: Header file for the oscilloscope data management.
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

#ifndef SCOPEDATA_H
#define SCOPEDATA_H


/*******************************************************************************
*  INCLUDES
*******************************************************************************/
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>


/*******************************************************************************
*  MACROS & DEFINES
*******************************************************************************/
/**
 * \defgroup scope_data_macros Scope Data Macros
 * \{ 
 */
#define SCOPEDATA_VAR_NAME_LEN   (12U)     /**< Fixed length of variable name */
#define SCOPEDATA_VAR_COUNT_MAX  (255U)    /**< Maximum number of registered variables */
/** \} */ /* end of scope_data_macros group */


/*******************************************************************************
*  TYPEDEFS & STRUCTS
*******************************************************************************/
/**
 * \defgroup scope_data_types Scope Data Types
 * \{ 
 */
/** Scope Data Variable-description Structure */
typedef struct {
    uint8_t     name[SCOPEDATA_VAR_NAME_LEN];          // Fixed-length variable name
    uint8_t*    data_addr;                             // Address of the variable in memory
    uint8_t     data_type;                             // Probe Scope data type (e.g., PROBE_SCOPE_FP32)
} SCOPEDATA_VAR_t;

/** Scope Data Structure */
typedef struct {
    uint8_t                  var_count;                // Number of registered variables (0-255)
    const SCOPEDATA_VAR_t*   var_list;                 // Pointer to variable array
} SCOPEDATA_t;
/** \} */ /* end of scope_data_types group */


/*******************************************************************************
*  EXPORTED VARIABLES
*******************************************************************************/
/**
 * \defgroup scope_data_variables Scope Data Variables
 * \{ 
 */
/** Global pointer to the active variable registry */
extern const SCOPEDATA_t* scope_data_reg_handler;
/** \} */ /* end of scope_data_variables group */


/*******************************************************************************
*  EXPORTED FUNCTIONS
*******************************************************************************/
/************************************************************
* Function Name: ScopeData_GetVarCount
*************************************************************
* Summary: Get the number of registered variables
*
* Parameters: void
* Returns: uint8_t - Number of registered variables (0-255)
************************************************************/
uint8_t ScopeData_GetVarCount(void);

/************************************************************
* Function Name: ScopeData_GetVarRec
*************************************************************
* Summary: Get the record of a registered variable by its index
*
* Parameters: index - Variable index (0-254)
* Returns: const SCOPEDATA_VAR_t* - Pointer to the variable-description structure
************************************************************/
const SCOPEDATA_VAR_t* ScopeData_GetVarRec(uint8_t index);

/************************************************************
* Function Name: ScopeData_Init
*************************************************************
* Summary: Initialize The Scope Data Registry
*
* Parameters: void
* Returns: void
************************************************************/
void ScopeData_Init(void);

#endif /* SCOPEDATA_H */
