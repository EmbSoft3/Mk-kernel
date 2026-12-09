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
* @file mk_event.h
* @brief Declaration of the public functions dedicated to the event fields.
* @date June 24, 2018
*
*/

#ifndef MK_EVENT_H
#define MK_EVENT_H

/**
 * @fn T_mkCode mk_event_create ( T_mkEvent** p_mkEvent, uint32_t p_mkType, uint32_t p_mkAreaType, uint32_t p_mkFlag );
 * @brief This function creates an event field.
 *
 * @param[out] p_mkEvent    This parameter contains the address of a pointer of type \ref T_mkEvent*.
 * @param[in]  p_mkType     This parameter contains the type of the event field. The following constants can be used:
 *                          \li \ref K_MK_ID_EVENT_SINGLE : only one task can be waiting for the event field.
 *                          \li \ref K_MK_ID_EVENT_MULTI  : an unlimited number of tasks can be waiting for the event field.
 * @param[in]  p_mkAreaType This parameter contains the protection level of the event field. The following constants can be used:
 *                          \li \ref K_MK_AREA_PROTECTED   : the event field is protected, it cannot be manipulated by non-privileged tasks.
 *                          \li \ref K_MK_AREA_UNPROTECTED : the event field is not protected, it can be manipulated by privileged or non-privileged tasks.
 * @param[in]  p_mkFlag     This parameter contains the initial value of the event field. Bits 30 and 31 are ignored.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK           : the event field has been created.
 *         \li \ref K_MK_ERROR_PARAM  : the event field has not been created because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_MALLOC : the event field has not been created because the maximum number of fields that can be allocated has been reached.
 *         \li \ref K_MK_ERROR_ISR    : the event field has not been created because this function has been executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT  : the event field has not been created because a non-privileged task cannot create a protected field.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The \ref K_MK_SCHEDULER_MAX_NUMBER_OF_EVENTS constant defines the maximum number of event fields that can be created.
 *
 */

T_mkCode mk_event_create ( T_mkEvent** p_mkEvent, uint32_t p_mkType, uint32_t p_mkAreaType, uint32_t p_mkFlag );

/**
 * @fn T_mkCode mk_event_set ( T_mkEvent* p_mkEvent, uint32_t p_mkFlag );
 * @brief This function sets events in a field without modifying the events that are already set. The task(s) waiting for one or more events whose condition is satisfied are then woken up.
 *
 * @param[in,out] p_mkEvent This parameter contains the address of a structure of type \ref T_mkEvent.
 * @param[in]     p_mkFlag  This parameter contains the mask of the events to set (bits 0 to 29).
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the events have been set.
 *         \li \ref K_MK_ERROR_PARAM : the events have not been set because the parameter is invalid.
 *         \li \ref K_MK_ERROR_RIGHT : the events have not been set because a non-privileged task cannot manipulate a protected field.
 *
 * @note This function can be executed in an interrupt vector.
 * @note If the p_mkFlag parameter is zero, the field is not modified and the function returns \ref K_MK_OK.
 * @note The values of bits 30 and 31 of the p_mkFlag parameter are ignored.
 *
 * @warning This function enters a critical section if it is executed from an interrupt vector. It temporarily masks the interrupts whose numerical priority is greater than or equal to
 *          \ref K_MK_SCHEDULER_MASK_PRIORITY. The mask is automatically lifted before exiting.
 *
 */

T_mkCode mk_event_set ( T_mkEvent* p_mkEvent, uint32_t p_mkFlag );

/**
 * @fn T_mkCode mk_event_clear ( T_mkEvent* p_mkEvent, uint32_t p_mkFlag );
 * @brief This function resets events of a field without waking up any task.
 *
 * @param[in,out] p_mkEvent This parameter contains the address of a structure of type \ref T_mkEvent.
 * @param[in]     p_mkFlag  This parameter contains the mask of the events to reset (bits 0 to 29).
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the events have been reset.
 *         \li \ref K_MK_ERROR_PARAM : the events have not been reset because the parameter is invalid.
 *         \li \ref K_MK_ERROR_RIGHT : the events have not been reset because a non-privileged task cannot manipulate a protected field.
 *
 * @note This function can be executed in an interrupt vector.
 * @note If the p_mkFlag parameter is zero, the field is not modified and the function returns \ref K_MK_OK.
 * @note The values of bits 30 and 31 of the p_mkFlag parameter are ignored.
 *
 * @warning This function enters a critical section if it is executed from an interrupt vector. It temporarily masks the interrupts whose numerical priority is greater than or equal to
 *          \ref K_MK_SCHEDULER_MASK_PRIORITY. The mask is automatically lifted before exiting.
 *
 */

T_mkCode mk_event_clear ( T_mkEvent* p_mkEvent, uint32_t p_mkFlag );

/**
 * @fn T_mkCode mk_event_wait ( T_mkEvent* p_mkEvent, uint32_t p_mkInFlag, uint32_t* p_mkOutFlag, uint32_t p_mkTick );
 * @brief This function waits for one or more events to be set. If the condition is not satisfied, the task can be blocked until the events are set.
 *
 * @param[in,out] p_mkEvent   This parameter contains the address of a structure of type \ref T_mkEvent.
 * @param[in]     p_mkInFlag  This parameter contains the mask of the expected events (bits 0 to 29) combined with the control options. This mask must contain at least one event,
 *                            the options alone are not sufficient. The following constants can be used:
 *                            \li \ref K_MK_EVENT_OR        : the condition is satisfied when at least one expected event is set.
 *                            \li \ref K_MK_EVENT_AND       : the condition is satisfied when all the expected events are set.
 *                            \li \ref K_MK_EVENT_CLEAR     : the expected events are reset when the condition is satisfied.
 *                            \li \ref K_MK_EVENT_NO_CLEAR  : the expected events are not reset when the condition is satisfied.
 *
 * @param[out]    p_mkOutFlag This parameter contains the address of a variable storing the value of the event field at the moment the condition was satisfied (before any reset).
 * @param[in]     p_mkTick    This parameter contains the maximum blocking duration of the task. It can take the following values:
 *                            \li 0x0              : the function returns immediately if the condition is not satisfied (\ref K_MK_ERROR_TIMEOUT is returned).
 *                            \li 0x1 to 0xFFFFFFFE : the task is blocked for the specified duration (in multiples of ticks) as long as the condition is not satisfied.
 *                            \li 0xFFFFFFFF       : the task is blocked as long as the condition is not satisfied (the \ref K_MK_TASK_WAIT_FOREVER constant can be used).
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK                  : the condition has been satisfied.
 *         \li \ref K_MK_ERROR_TIMEOUT       : the condition has not been satisfied within the allotted time.
 *         \li \ref K_MK_ERROR_PARAM         : the setting of the events has not been checked because at least one parameter is invalid or because no event is expected.
 *         \li \ref K_MK_ERROR_ISR           : the setting of the events has not been checked because the function has been executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_NOT_AVAILABLE : the setting of the events has not been checked because a task is already waiting for the field (SINGLE type field only).
 *         \li \ref K_MK_ERROR_RIGHT         : the setting of the events has not been checked because a non-privileged task cannot manipulate a protected field.
 *         \li \ref K_MK_ERROR_UNEXPECTED    : the setting of the events has not been checked because the event field has been destroyed while the task was blocked.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note When several tasks are blocked on the same field (MULTI type), they are examined in decreasing order of priority.
 *
 */

T_mkCode mk_event_wait ( T_mkEvent* p_mkEvent, uint32_t p_mkInFlag, uint32_t* p_mkOutFlag, uint32_t p_mkTick );

/**
 * @fn T_mkCode mk_event_delete ( T_mkEvent* p_mkEvent );
 * @brief This function destroys an event field.
 * @param[in,out] p_mkEvent This parameter contains the address of a structure of type \ref T_mkEvent.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the event field has been destroyed.
 *         \li \ref K_MK_ERROR_PARAM : the event field has not been destroyed because the parameter is invalid.
 *         \li \ref K_MK_ERROR_ISR   : the event field has not been destroyed because the function has been executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT : the event field has not been destroyed because a non-privileged task cannot manipulate a protected field.
 *
 * @note This function cannot be executed in an interrupt vector.
 *
 * @warning When the event field is destroyed, the tasks blocked by the \ref mk_event_wait function are woken up. They then return the \ref K_MK_ERROR_UNEXPECTED error.
 *
 */

T_mkCode mk_event_delete ( T_mkEvent* p_mkEvent );

/**
 *
 */

#endif