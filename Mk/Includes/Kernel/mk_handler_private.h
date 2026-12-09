/**
*
* @copyright Copyright (C) 2018-2026 RENARD Mathieu. All rights reserved.
*
* This file is part of Mk.
*
* Mk is free software. Redistribution and use in source and binary forms, with or
* without modification, are permitted provided that the following conditions are
* met:
*
*    1. Redistributions of source code must retain the above copyright notice,
*       this list of conditions and the following disclaimer.
*    2. Redistributions in binary form must reproduce the above copyright notice,
*       this list of conditions and the following disclaimer in the documentation
*       and/or other materials provided with the distribution.
*    3. Neither the name of the copyright holder nor the names of its contributors
*       may be used to endorse or promote products derived from this software
*       without specific prior written permission.
*
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
* ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
* WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
* IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
* INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
* BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
* DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
* LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
* OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
* ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*
* @file mk_handler_private.h
* @brief Declaration of the private functions dedicated to the critical error handlers.
* @date June 16, 2018
*
*/

#ifndef MK_HANDLER_PRIVATE_H
#define MK_HANDLER_PRIVATE_H

/**
 * @fn void mk_handler_nmiFault ( void );
 * @brief This function is the error handler of the NMI exception. If a callback function has been referenced, it executes it. Otherwise, it blocks in an infinite loop.
 *
 * @return Not applicable.
 *
 * @note The address of this function must be referenced in the interrupt vector table.
 *
 */

void mk_handler_nmiFault ( void );

/**
 * @fn void mk_handler_busFault ( void );
 * @brief This function is the error handler of the BusFault exception. If a callback function has been referenced, it executes it. Otherwise, it blocks in an infinite loop.
 *
 * @return Not applicable.
 *
 * @note The address of this function must be referenced in the interrupt vector table.
 *
 */

void mk_handler_busFault ( void );

/**
 * @fn void mk_handler_hardFault ( void );
 * @brief This function is the error handler of the HardFault exception. If a callback function has been referenced, it executes it. Otherwise, it blocks in an infinite loop.
 *
 * @return Not applicable.
 *
 * @note The address of this function must be referenced in the interrupt vector table.
 *
 */

void mk_handler_hardFault ( void );

/**
 * @fn void mk_handler_memFault ( void );
 * @brief This function is the error handler of the MemManageFault exception. If a callback function has been referenced, it executes it. Otherwise, it blocks in an infinite loop.
 *
 * @return Not applicable.
 *
 * @note The address of this function must be referenced in the interrupt vector table.
 * @note This exception can be triggered following an access violation detected by the MPU or explicitly by another handler.
 *
 */

void mk_handler_memFault ( void );

/**
 * @fn void mk_handler_usageFault ( void );
 * @brief This function is the error handler of the UsageFault exception. If a callback function has been referenced, it executes it. Otherwise, it blocks in an infinite loop.
 *
 * @return Not applicable.
 *
 * @note The address of this function must be referenced in the interrupt vector table.
 *
 */

void mk_handler_usageFault  ( void );

/**
 * @fn void mk_handler_fpuFault ( void );
 * @brief This function is the error handler of the floating-point unit (FPU) exception. If a callback function has been referenced, it executes it. Otherwise, it blocks in an infinite loop.
 *
 * @return Not applicable.
 *
 * @note The address of this function must be referenced in the interrupt vector table.
 *
 */

void mk_handler_fpuFault ( void );

/**
 * @fn void mk_handler_stackFault ( void );
 * @brief This function is executed by the kernel when a stack overflow is detected. If a callback function has been referenced, it executes it. Otherwise, it blocks in an infinite loop.
 *
 * @return Not applicable.
 *
 */

void mk_handler_stackFault ( void );

/**
 * @fn void mk_handler_rightFault ( void );
 * @brief This function is executed by the kernel when a system call has been made with an insufficient rights level. If a callback function has been referenced, it executes it.
 *        Otherwise, it performs no action.
 *
 * @return Not applicable.
 *
 * @note System calls must not be executed in the \c rightFault callback function.
 *
 */

void mk_handler_rightFault ( void );

/**
 * @fn void mk_handler_handleFault ( T_mkAddr p_mkHandle );
 * @brief This function is executed by the kernel when a system call has been made with an invalid instance. If a callback function has been referenced, it executes it.
 *        Otherwise, it performs no action.
 * @param[in] p_mkHandle This parameter contains the address of the invalid instance.
 *
 * @return Not applicable.
 *
 * @note System calls must not be executed in the \c handleFault callback function.
 *
 */

void mk_handler_handleFault ( T_mkAddr p_mkHandle );

/**
 * @fn void mk_handler_callbackFault ( T_mkCode p_mkResult );
 * @brief This function is executed by the kernel when an internal error occurs in a callback manager. If a callback function has been referenced, it executes it.
 *        Otherwise, it performs no action.
 * @param[in] p_mkResult This parameter contains the return code that caused the error.
 *
 * @return Not applicable.
 *
 */

void mk_handler_callbackFault ( T_mkCode p_mkResult );

/**
 * @fn void mk_handler_kernelFault ( T_mkKernelError p_mkCode, T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );
 * @brief This function is executed by the kernel when an internal error occurs. If a callback function has been referenced, it executes it. Otherwise, it blocks in an infinite loop.
 *
 * @param[in] p_mkCode   This parameter contains the code of the error encountered. The possible values are listed in the \ref T_mkKernelError type.
 * @param[in] p_mkObject This parameter contains the address of the \ref T_mkSVCObject object holding the system call parameters when the error was encountered.
 * @param[in] p_mkStatus This parameter contains a flag indicating whether the system call was made from an interrupt vector (value 1) or not (value 0).
 *
 * @return Not applicable.
 *
 */

void mk_handler_kernelFault ( T_mkKernelError p_mkCode, T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 *
 */

#endif