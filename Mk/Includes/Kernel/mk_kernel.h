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
* @file mk_kernel.h
* @brief Declaration of the public functions dedicated to the kernel configuration.
* @date March 10, 2018
*
*/

#ifndef MK_KERNEL_H
#define MK_KERNEL_H

/**
 * @fn T_mkCode mk_init ( uint32_t p_mkType, uint32_t* p_mkStack, uint32_t p_mkStackSize );
 * @brief This function initializes the kernel.
 *
 * @param[in] p_mkType      This parameter contains the kernel initialization mode. The following constants can be used:
 *                          \li \ref K_MK_MODE_DEFAULT  : the kernel is initialized in classic mode (without floating-point computation). The FPU is not initialized and no dedicated space is allocated
 *                                                        in the task stacks to save its registers.
 *                          \li \ref K_MK_MODE_FLOATING : the kernel is initialized in floating mode. The FPU is initialized and a dedicated space is reserved in the task stacks to save
 *                                                        its registers.
 *
 * @param[in] p_mkStack     This parameter contains the address of the main program stack (32-bit aligned).
 * @param[in] p_mkStackSize This parameter contains the size of the main program stack (in multiples of 32-bit words).
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the kernel has been initialized.
 *         \li \ref K_MK_ERROR_PARAM : the kernel has not been initialized because at least one parameter is invalid.
 *
 * @note This function cannot be executed in an interrupt vector.
 *
 */

T_mkCode mk_init ( uint32_t p_mkType, uint32_t* p_mkStack, uint32_t p_mkStackSize );

/**
 * @fn T_mkCode mk_createIdle ( uint32_t* p_mkStack, uint32_t p_mkStackSize, T_mkAddress p_mkFunction, T_mkAddr p_mkArg );
 * @brief This function initializes the idle task attributes. This task is privileged and non-floating.
 *
 * @param[in] p_mkStack     This parameter contains the address of the idle program stack (32-bit aligned).
 * @param[in] p_mkStackSize This parameter contains the size of the idle program stack (in multiples of 32-bit words).
 * @param[in] p_mkFunction  This parameter contains the entry point of the idle program.
 * @param[in] p_mkArg       This parameter contains the argument of the idle program.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the idle task attributes have been initialized.
 *         \li \ref K_MK_ERROR_PARAM : the idle task attributes have not been initialized because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_INIT  : the idle task attributes have not been initialized because the kernel is not initialized.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The idle task can only be configured if the kernel is not running.
 *
 */

T_mkCode mk_createIdle ( uint32_t* p_mkStack, uint32_t p_mkStackSize, T_mkAddress p_mkFunction, T_mkAddr p_mkArg );

/**
 * @fn T_mkCode mk_start ( uint32_t p_mkTick );
 * @brief This function starts the kernel.
 * @param[in] p_mkTick This parameter contains the period of a kernel "Tick". If this parameter is zero, the system timer is disabled.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the kernel has been started.
 *         \li \ref K_MK_ERROR_INIT  : the kernel has not started because it is not initialized, the idle task has not been configured or the kernel is already running.
 *         \li \ref K_MK_ERROR_RIGHT : the kernel has not started because the processor execution level is not sufficient.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note If this function succeeds, the result will only be known after a call to the \ref mk_stop function.
 *
 * @warning This function enters a critical section during its execution. It temporarily masks the interrupts whose numerical priority is greater than or equal to
 *          \ref K_MK_SCHEDULER_MASK_PRIORITY. The mask is automatically lifted before exiting.
 *
 */

T_mkCode mk_start ( uint32_t p_mkTick );

/**
 * @fn T_mkCode mk_restart ( uint32_t p_mkTick );
 * @brief This function is identical to the \ref mk_start function, except that it allows the kernel activity to be restarted after a call to the \ref mk_stop function.
 * @param[in] p_mkTick This parameter contains the period of a kernel "Tick". If this parameter is zero, the system timer is disabled.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the kernel has been restarted.
 *         \li \ref K_MK_ERROR_INIT  : the kernel has not been restarted because it is not initialized, the idle task has not been configured or the kernel is already running.
 *         \li \ref K_MK_ERROR_RIGHT : the kernel has not been restarted because the processor execution level is not sufficient.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note If this function succeeds, the result will only be known after a call to the \ref mk_stop function.
 *
 * @warning This function enters a critical section during its execution. It temporarily masks the interrupts whose numerical priority is greater than or equal to
 *          \ref K_MK_SCHEDULER_MASK_PRIORITY. The mask is automatically lifted before exiting.
 *
 */

T_mkCode mk_restart ( uint32_t p_mkTick );

/**
 * @fn T_mkCode mk_stop ( void );
 * @brief This function stops the kernel. Following the stop, the main task context is loaded into memory.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the kernel has been stopped.
 *         \li \ref K_MK_ERROR_INIT  : the kernel has not been stopped because it is not running.
 *         \li \ref K_MK_ERROR_RIGHT : the kernel has not been stopped because the processor execution level is not sufficient.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note If this function succeeds, the result will only be known after a call to the \ref mk_restart function.
 *
 * @warning This function enters a critical section during its execution. It temporarily masks the interrupts whose numerical priority is greater than or equal to
 *          \ref K_MK_SCHEDULER_MASK_PRIORITY. The mask is automatically lifted before exiting.
 *
 */

T_mkCode mk_stop ( void );

/**
 * @fn uint32_t mk_getTick ( void );
 * @brief This function returns the value of the system tick.
 *
 * @return This function returns the value of the system tick. Due to the preemption mechanisms, the value returned by this function is not necessarily equal to the value
 *         stored in the scheduler.
 *
 */

uint32_t mk_getTick ( void );

/**
 *
 */

#endif