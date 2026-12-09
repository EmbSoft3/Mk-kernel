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
* @file mk_scheduler_private.h
* @brief Declaration of the private functions dedicated to the kernel scheduler.
* @date March 4, 2018
*
*/

#ifndef MK_SCHEDULER_PRIVATE_H
#define MK_SCHEDULER_PRIVATE_H

/**
 * @fn void mk_scheduler_handle ( void );
 * @brief This function implements the SVC interrupt vector in charge of system calls (SVC).
 *
 * @return Not applicable.
 * @note The address of this function must be written in the interrupt vector table.
 *
 */

void mk_scheduler_handle ( void );

/**
 * @fn void _mk_scheduler_tick ( void );
 * @brief This function implements the systick interrupt vector.
 *
 * @return Not applicable.
 * @note The address of this function must be written in the interrupt vector table.
 *
 */

void _mk_scheduler_tick ( void );

/**
 * @fn void _mk_scheduler_switch ( void );
 * @brief This function performs a context switch. The selected context is that of the highest-priority
 *        task.\n A ROUND-ROBIN policy is applied between two tasks of the same priority.
 *
 * @return Not applicable.
 * @note The address of this function must be written in the interrupt vector table.
 *
 */

void _mk_scheduler_switch ( void );

/**
 * @fn void _mk_scheduler_create ( T_mkTask* p_task, uint32_t p_type );
 * @brief This function initializes the context of a task. The context can be of floating or non-floating type.
 *
 * @param[in,out] p_task Address of a task of type \ref T_mkTask.
 * @param[in]     p_type Type of the task context.
 *                       The constants \ref K_MK_TYPE_DEFAULT and \ref K_MK_TYPE_FLOATING can be used.
 *
 * @return Not applicable.
 * @note A floating task can only be initialized if the kernel is initialized in floating mode (see function \ref mk_init).
 *
 */

void _mk_scheduler_create ( T_mkTask* p_task, uint32_t p_type );

/**
 * @fn void mk_scheduler_enableSysTick ( uint32_t p_mkTick );
 * @brief This function configures and enables the systick peripheral. \n
 *        The trigger period of the interrupt vector is configured from the system clock frequency
 *        and the parameter p_mkTick.
 *
 * @param[in] p_mkTick Value of the kernel time tick.
 *
 * @return Not applicable.
 *
 */

void mk_scheduler_enableSysTick ( uint32_t p_mkTick );

/**
 * @fn void mk_scheduler_disableSysTick ( void );
 * @brief This function disables the systick peripheral.
 *
 * @return Not applicable.
 *
 */

void mk_scheduler_disableSysTick ( void );

/**
 * @fn void mk_scheduler_pend ( uint32_t p_mkStatus );
 * @brief This function triggers a context switch.
 * @param[in] p_mkStatus Flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return Not applicable.
 *
 */

void mk_scheduler_pend ( uint32_t p_mkStatus );

/**
 * @fn void mk_scheduler_load ( void );
 * @brief This function computes the CPU load of all the kernel tasks.
 *
 * @return Not applicable.
 *
 */

void mk_scheduler_load ( void );

/**
 * @fn void mk_scheduler_wake ( void );
 * @brief This function places the tasks whose delay has expired in the list of tasks
 *        ready to run. If necessary, a priority disinheritance is performed (mutex).
 *
 * @return Not applicable.
 *
 */

void mk_scheduler_wake ( void );

/**
 * @fn void mk_scheduler_checkHealth ( void );
 * @brief This function checks the consistency of the kernel internal data.
 *
 * @return Not applicable.
 *
 */

void mk_scheduler_checkHealth ( void );

/**
 * @fn uint32_t _mk_scheduler_mask ( uint32_t p_priority );
 * @brief This function masks a set of interrupts. The interrupts whose priority is lower than or equal
 *        to p_priority are masked (they are placed in the pending queue of the NVIC peripheral).
 *        The new mask is taken into account only if its value is greater than the mask initially
 *        present in the NVIC register.
 *
 * @param[in] p_priority Value of the priority to apply. It must be in the range [0 to 15].
 *
 * @return This function returns the priority value of the BASEPRI register before the new value is written.
 * @warning Due to a hardware bug, a software patch is applied to this function. The description is available
 *          in the definition of the function.
 * @warning This function has no effect if the processor is in user mode.
 *
 */

uint32_t _mk_scheduler_mask ( uint32_t p_priority );

/**
 * @fn uint32_t _mk_scheduler_maskFromIsr ( uint32_t p_priority );
 * @brief This function executes the function _mk_scheduler_mask() only if the processor is in handler mode.
 *
 * @param[in] p_priority Value of the priority to apply. It must be in the range [0 to 15].
 *
 * @return This function returns the priority value of the BASEPRI register before the new value is written.
 * @warning Due to a hardware bug, a software patch is applied to this function. The description is available
 *          in the definition of the function.
 *
 */

uint32_t _mk_scheduler_maskFromIsr ( uint32_t p_priority );

/**
 * @fn void _mk_scheduler_unmask ( uint32_t p_priority );
 * @brief This function unmasks a set of interrupts. 
 *
 * @param[in] p_priority Value of the priority to apply. It must be in the range [0 to 15].
 *
 * @return Not applicable.
 * @warning Due to a hardware bug, a software patch is applied to this function. The description is available
 *          in the definition of the function.
 * @warning This function has no effect if the processor is in user mode.
 * 
 */

void _mk_scheduler_unmask ( uint32_t p_priority );

/**
 * @fn void _mk_scheduler_unmaskFromIsr ( uint32_t p_priority );
 * @brief This function executes the function _mk_scheduler_unmask() only if the processor is in handler mode.
 *
 * @param[in] p_priority Value of the priority to apply. It must be in the range
 *                       [0 to 15].
 *
 * @return Not applicable.
 * @warning Due to a hardware bug, a software patch is applied to this function. The description is available
 *          in the definition of the function.
 *
 */

void _mk_scheduler_unmaskFromIsr ( uint32_t p_priority );

/**
 * @fn uint32_t mk_scheduler_isr ( void );
 * @brief This function returns the number of the interrupt vector currently being executed.
 *
 * @return This function returns the number of the vector currently being executed [0 to 255]. \n
 *         The value 16 can be subtracted from the result of this function to obtain the interrupt request number.
 *         The value 0 indicates that no exception is currently being executed. The value 1 is reserved.
 */

uint32_t mk_scheduler_isr ( void );

/**
 * @fn uint32_t _mk_scheduler_privileged ( void );
 * @brief This function provides the execution mode of the processor.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_MODE_HANDLER : the processor is running in supervisor mode.
 *         \li \ref K_MK_MODE_THREAD  : the processor is running in user mode.
 */

uint32_t _mk_scheduler_privileged ( void );

/**
 * @fn uint32_t _mk_scheduler_priority ( void );
 * @brief This function provides the maximum priority value of the priority register.
 *
 * @return This function returns a value between [0 and 15].
 */

uint32_t _mk_scheduler_priority ( void );

/**
 * @fn T_mkTask* mk_scheduler_getIdleTask ( void );
 * @brief This function returns the address of the idle task.
 *
 * @return This function returns the address of the idle task.
 */

T_mkTask* mk_scheduler_getIdleTask ( void );

/**
 *
 */

#endif