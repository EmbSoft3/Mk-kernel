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
* @file mk_task.h
* @brief Declaration of the public functions dedicated to tasks.
* @date March 4, 2018
*
*/

#ifndef MK_TASK_H
#define MK_TASK_H

/**
 * @fn T_mkCode mk_task_setTaskCtrlBlock ( T_mkTaskCtrlBlock* p_mkAttribute, uint32_t p_mkType, uint32_t p_mkIdentifier, uint32_t p_mkPriority, T_mkAddr p_mkOwner );
 * @brief This function writes the values of the 'type', 'identifier', 'priority' and 'owner' attributes into a structure of type \ref T_mkTaskCtrlBlock.
 *
 * @param[out]    p_mkAttribute  Address of a structure of type \ref T_mkTaskCtrlBlock.
 * @param[in]     p_mkType       Type of the task to create. The task type can take the following values:
 *                               \li \ref K_MK_TYPE_DEFAULT             : the task context is non-floating, the task is unprivileged.
 *                               \li \ref K_MK_TYPE_PRIVILEGED          : the task context is non-floating, the task is privileged.
 *                               \li \ref K_MK_TYPE_FLOATING            : the task context is floating, the task is unprivileged.
 *                               \li \ref K_MK_TYPE_FLOATING_PRIVILEGED : the task context is floating, the task is privileged.
 * @param[in]     p_mkIdentifier Identifier of the task to create. The value can range from [0 to 0xFFFFFFFF].
 *                               The values \ref K_MK_TASK_ID_MAIN and \ref K_MK_TASK_ID_IDLE are reserved.
 * @param[in]     p_mkPriority   Priority of the task to create. The priority value can range from 1 to \ref K_MK_SCHEDULER_PRIORITY_NUMBER (the highest).
 * @param[in]     p_mkOwner      Address of the task owner. This parameter can be null (\ref K_MK_NULL) if no owner exists. This parameter has no effect when the
 *                               p_mkOwner attribute of the creating task is non-null (owner inheritance). This rule does not apply to interrupts.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the task attributes have been written.
 *         \li \ref K_MK_ERROR_PARAM : the attributes have not been written because the parameter 'p_mkAttribute' is invalid.
 *
 */

T_mkCode mk_task_setTaskCtrlBlock ( T_mkTaskCtrlBlock* p_mkAttribute, uint32_t p_mkType, uint32_t p_mkIdentifier, uint32_t p_mkPriority, T_mkAddr p_mkOwner );

/**
 * @fn T_mkCode mk_task_create ( T_mkTask** p_mkHandle, T_mkStack* p_mkStack, T_mkPool* p_mkPool, T_mkTaskCtrlBlock* p_mkAttribute, T_mkAddress p_mkFunction, T_mkAddr p_mkArg );
 * @brief This function creates a new task. Following its creation, the task is in the \ref K_MK_STATE_READY state.
 *
 * @param[out]     p_mkHandle     Address of a task pointer of type \ref T_mkTask*. If this function is called from an interrupt vector,
 *                                this parameter must be \ref K_MK_NULL.
 * @param[in]      p_mkStack      Address of a structure of type \ref T_mkStack. This structure stores the information required to create a static stack.
 *                                If a dynamic stack must be created, this parameter must be \ref K_MK_NULL.
 * @param[in]      p_mkPool       Address of a structure of type \ref T_mkPool. This structure stores the information of the fixed-size allocation manager
 *                                that will be used to dynamically allocate the stack. If a static stack must be created, this parameter must be \ref K_MK_NULL.
 * @param[in]      p_mkAttribute  Address of a structure of type \ref T_mkTaskCtrlBlock. This structure stores the attributes of the task to create.
 * @param[in]      p_mkFunction   Address of the start function.
 * @param[in]      p_mkArg        Value of the task argument.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK           : the task has been started.
 *         \li \ref K_MK_ERROR_PARAM  : the task has not been started because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_MALLOC : the task has not been started because the maximum number of tasks that can be allocated has been reached, the amount of memory
 *                                      available in the fixed-size allocation manager is insufficient or the stack size is insufficient.
 *         \li \ref K_MK_ERROR_RIGHT  : the task has not been started because an unprivileged task cannot create a privileged task.
 *
 * @note This function can be executed in an interrupt vector. The parameter 'p_mkHandle' must be null in this case.
 * @note If at least one task is of floating type, the kernel must be initialized in floating mode (function \ref mk_init).
 *
 * @warning This function enters a critical section when it is executed from an interrupt vector. It temporarily masks the interrupts whose numerical priority
 *          is greater than or equal to \ref K_MK_SCHEDULER_MASK_PRIORITY. The mask is automatically released before exiting.
 *
 */

T_mkCode mk_task_create ( T_mkTask** p_mkHandle, T_mkStack* p_mkStack, T_mkPool* p_mkPool, T_mkTaskCtrlBlock* p_mkAttribute, T_mkAddress p_mkFunction, T_mkAddr p_mkArg );

/**
 * @fn T_mkCode mk_task_terminate ( T_mkTask* p_mkTask );
 * @brief This function deletes a task. The memory or the objects allocated by this task are not released.
 *
 * @param[in] p_mkTask Address of the task to delete. It can take the value \ref K_MK_NULL to designate the current task.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the task has been deleted.
 *         \li \ref K_MK_ERROR_RIGHT : the task has not been deleted because an unprivileged task cannot delete a privileged task.
 *
 * @warning This function enters a critical section when it is executed from an interrupt vector. It temporarily masks the interrupts whose numerical priority
 *          is greater than or equal to \ref K_MK_SCHEDULER_MASK_PRIORITY. The mask is automatically released before exiting.
 *
 */

T_mkCode mk_task_terminate ( T_mkTask* p_mkTask );

/**
 * @fn T_mkCode mk_task_yield ( void );
 * @brief This function triggers a context switch.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK        : the context switch has been performed.
 *         \li \ref K_MK_ERROR_ISR : the context switch has not been performed because this function was executed in an interrupt vector.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note If no task with the same priority as the current task exists, the current task resumes its execution.
 *
 */

T_mkCode mk_task_yield ( void );

/**
 * @fn T_mkCode mk_task_sleep ( uint32_t p_mkTick );
 * @brief This function stops the execution of the current task for a defined duration. The wake-up tick is computed by adding the duration 'p_mkTick'
 *        to the current kernel tick.
 *
 * @param[in] p_mkTick Duration of the delay [in multiples of ticks]. It can take the values [1 to 0xFFFFFFFF].
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the delay has been performed.
 *         \li \ref K_MK_ERROR_PARAM : the delay has not been performed because the value of the parameter 'p_mkTick' is null.
 *         \li \ref K_MK_ERROR_ISR   : the delay has not been performed because this function was executed in an interrupt vector.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note If a higher-priority task preempts the current task, the latter resumes its execution after a delay at least equal to the specified duration,
 *       once the tasks of higher or equal priority have finished executing.
 *
 */

T_mkCode mk_task_sleep ( uint32_t p_mkTick );

/**
 * @fn T_mkCode mk_task_delay ( uint32_t p_mkTick );
 * @brief This function stops the execution of the current task for a duration relative to the reference tick.\n
 *        The wake-up tick is computed by adding the duration 'p_mkTick' to the reference tick of the task. If this wake-up tick has already elapsed
 *        at the time of the call, the task is not delayed and its reference tick is immediately updated to the current value of the kernel tick counter.
 *        Otherwise, the task is placed in the list of delayed tasks until this wake-up tick.\n
 *        The reference tick of a task is initially null.
 *
 * @param[in] p_mkTick Duration of the delay [in multiples of ticks]. It can take the values [1 to 0xFFFFFFFF].
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the delay has been performed.
 *         \li \ref K_MK_ERROR_PARAM : the delay has not been performed because the value of the parameter 'p_mkTick' is null.
 *         \li \ref K_MK_ERROR_ISR   : the delay has not been performed because this function was executed in an interrupt vector.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note If a higher-priority task preempts the current task, the latter resumes its execution after a delay at least equal to the specified duration,
 *       once the tasks of higher or equal priority have finished executing.
 *
 */

T_mkCode mk_task_delay ( uint32_t p_mkTick );

/**
 * @fn T_mkCode mk_task_resume ( T_mkTask* p_mkTask );
 * @brief This function resumes a suspended task.
 *
 * @param[in] p_mkTask Address of the task to resume.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the task has been resumed.
 *         \li \ref K_MK_ERROR_PARAM : the task has not been resumed because the parameter is invalid or because the state of the task to resume is not the \ref K_MK_STATE_SUSPENDED state.
 *         \li \ref K_MK_ERROR_RIGHT : the task has not been resumed because an unprivileged task cannot resume a privileged task.
 *
 * @note A task can be suspended with the function \ref mk_task_suspend.
 *
 * @warning This function enters a critical section when it is executed from an interrupt vector. It temporarily masks the interrupts whose numerical priority
 *          is greater than or equal to \ref K_MK_SCHEDULER_MASK_PRIORITY. The mask is automatically released before exiting.
 *
 */

T_mkCode mk_task_resume ( T_mkTask* p_mkTask );

/**
 * @fn T_mkCode mk_task_suspend ( T_mkTask* p_mkTask );
 * @brief This function suspends a task.
 *
 * @param[in] p_mkTask Address of the task to suspend. It can take the value \ref K_MK_NULL to designate the current task.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the task has been suspended.
 *         \li \ref K_MK_ERROR_PARAM : the task has not been suspended because the state of the task to suspend is \ref K_MK_STATE_SUSPENDED or \ref K_MK_STATE_DELETED.
 *         \li \ref K_MK_ERROR_RIGHT : the task has not been suspended because an unprivileged task cannot suspend a privileged task.
 *
 * @note A task can be resumed with the function \ref mk_task_resume.
 *
 * @warning This function enters a critical section when it is executed from an interrupt vector. It temporarily masks the interrupts whose numerical priority
 *          is greater than or equal to \ref K_MK_SCHEDULER_MASK_PRIORITY. The mask is automatically released before exiting.
 *
 */

T_mkCode mk_task_suspend ( T_mkTask* p_mkTask );

/**
 * @fn T_mkCode mk_task_priority ( T_mkTask* p_mkTask, uint32_t p_mkPriority );
 * @brief This function changes the priority of a task.
 *
 * @param[in] p_mkTask     Address of the task whose priority must be changed. It can take the value \ref K_MK_NULL to designate the current task.
 * @param[in] p_mkPriority New priority value. The priority value can range from 1 to \ref K_MK_SCHEDULER_PRIORITY_NUMBER (the highest).
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the priority of the task has been changed.
 *         \li \ref K_MK_ERROR_PARAM : the priority of the task has not been changed because at least one parameter is invalid or the task is in an invalid state.
 *         \li \ref K_MK_ERROR_RIGHT : the priority of the task has not been changed because an unprivileged task cannot modify a privileged task.
 *
 * @note The priority of a task can be changed if it is in the \ref K_MK_STATE_READY, \ref K_MK_STATE_DELAYED or \ref K_MK_STATE_SUSPENDED state.
 * @note The priority of a task that owns a synchronization object of type \ref T_mkMutex cannot be changed.
 *
 * @warning This function enters a critical section when it is executed from an interrupt vector. It temporarily masks the interrupts whose numerical priority
 *          is greater than or equal to \ref K_MK_SCHEDULER_MASK_PRIORITY. The mask is automatically released before exiting.
 *
 */

T_mkCode mk_task_priority ( T_mkTask* p_mkTask, uint32_t p_mkPriority );

/**
 * @fn T_mkCode mk_task_getHandle ( T_mkTask** p_mkTask, uint32_t p_mkIdentifier );
 * @brief This function retrieves the address of a task from its identifier.
 *
 * @param[out] p_mkTask       Address of a task of type \ref T_mkTask.
 * @param[in]  p_mkIdentifier Identifier of the task whose address must be retrieved.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK                  : the address of the task has been retrieved.
 *         \li \ref K_MK_ERROR_PARAM         : the address of the task has not been retrieved because the parameter 'p_mkTask' is invalid.
 *         \li \ref K_MK_ERROR_ISR           : the address of the task has not been retrieved because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_NOT_AVAILABLE : the address of the task has not been retrieved because no task with this identifier exists.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The address of the idle task and of the main task cannot be retrieved using this function.
 * @note When two tasks have the same identifier, the address of the first task found is returned.
 *
 */

T_mkCode mk_task_getHandle ( T_mkTask** p_mkTask, uint32_t p_mkIdentifier );

/**
 * @fn T_mkTask* mk_task_getCurrent ( void );
 * @brief This function returns the address of the task currently running.
 *
 * @return The address of a task of type \ref T_mkTask.
 *
 */

T_mkTask* mk_task_getCurrent ( void );

/**
 * @fn T_mkCode mk_task_get ( T_mkTask* p_mkTask, uint32_t* p_mkAttribute, uint32_t p_mkOffset );
 * @brief This function retrieves the identifier, the type, the state or the priority of a task from its address.
 *
 * @param[in]  p_mkTask      Address of a task of type \ref T_mkTask.
 * @param[out] p_mkAttribute Value of the retrieved attribute.
 * @param[in]  p_mkOffset    Offset of the attribute that must be retrieved. The following constants can be used:
 *                           \li \ref K_MK_ID               : offset of the attribute id.
 *                           \li \ref K_MK_TYPE             : offset of the attribute type.
 *                           \li \ref K_MK_STATE            : offset of the attribute state.
 *                           \li \ref K_MK_PRIORITY         : offset of the attribute priority.
 *                           \li \ref K_MK_CURRENT_PRIORITY : offset of the attribute currentPriority.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the attribute has been retrieved.
 *         \li \ref K_MK_ERROR_PARAM : the attribute has not been retrieved because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_ISR   : the attribute has not been retrieved because this function was executed in an interrupt vector.
 *
 * @note This function cannot be executed in an interrupt vector.
 *
 */

T_mkCode mk_task_get ( T_mkTask* p_mkTask, uint32_t* p_mkAttribute, uint32_t p_mkOffset );

/**
 * @fn T_mkCode mk_task_getLoad ( T_mkTask* p_mkTask, uint32_t* p_mkTaskLoad );
 * @brief This function retrieves the CPU load of a task.
 *
 * @param[in]  p_mkTask     Address of the task whose load must be retrieved.
 * @param[out] p_mkTaskLoad Value of the CPU load of the task (as a percentage).
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the CPU load of the task has been retrieved.
 *         \li \ref K_MK_ERROR_PARAM : the CPU load of the task has not been retrieved because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_ISR   : the CPU load of the task has not been retrieved because this function was executed in an interrupt vector.
 *
 */

T_mkCode mk_task_getLoad ( T_mkTask* p_mkTask, uint32_t* p_mkTaskLoad );

/**
 *
 */

#endif