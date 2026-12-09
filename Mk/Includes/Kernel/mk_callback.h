/**
*
* @copyright Copyright (C) 2020-2026 RENARD Mathieu. All rights reserved.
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
* @file mk_callback.h
* @brief Declaration of the public functions dedicated to the callback handlers.
* @date August 9, 2020
*
*/

#ifndef MK_CALLBACK_H
#define MK_CALLBACK_H

/**
 * @fn T_mkCode mk_callback_createManagers ( uint32_t p_mkStackType );
 * @brief This function initializes the privileged and unprivileged callback managers of the kernel. Each manager consists of a task, its stack and a message box.
 *
 * @param[in] p_mkStackType This parameter contains the type of the tasks of the two managers. The following constants can be used:
 *                          \li \ref K_MK_TYPE_FLOATING : the tasks are of floating type. The callback functions can use the FPU.
 *                          \li \ref K_MK_TYPE_DEFAULT  : the manager tasks are of non-floating type.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK           : the two callback managers have been created.
 *         \li \ref K_MK_ERROR_PARAM  : the managers have not been created because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_MALLOC : the managers have not been created because the maximum number of tasks, message boxes or messages that can be allocated has been reached.
 *         \li \ref K_MK_ERROR_RIGHT  : the managers have not been created because a non-privileged task cannot create a privileged task.
 *         \li \ref K_MK_ERROR_INIT   : the managers have not been created because the kernel is not initialized.
 *         \li \ref K_MK_ERROR_ISR    : the managers have not been created because this function has been executed in an interrupt vector.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note This function must be executed after the kernel initialization and before the use of any other function of the module. It can be called before the kernel is started.
 * @note This function consumes two tasks, two message boxes and twice \ref K_MK_CALLBACK_MESSAGES_NUMBER messages.
 * @note The stack size and the priority of the manager tasks are defined at compilation (see \ref K_MK_CALLBACK_STACK_SIZE, \ref K_MK_CALLBACK_PRIVILEGED_PRIORITY and \ref K_MK_CALLBACK_UNPRIVILEGED_PRIORITY).
 *
 */

T_mkCode mk_callback_createManagers ( uint32_t p_mkStackType );

/**
 * @fn T_mkCode mk_callback_createHandler ( T_mkCallbackHandler** p_mkHandler, uint32_t p_mkAreaType );
 * @brief This function creates a callback handler.
 *
 * @param[out] p_mkHandler   This parameter contains the address of a pointer of type \ref T_mkCallbackHandler*.
 * @param[in]  p_mkAreaType  This parameter contains the protection type of the handler. The following constants can be used:
 *                           \li \ref K_MK_AREA_PROTECTED   : the handler is protected, it cannot be manipulated by non-privileged tasks. If it is created by a privileged task,
 *                                                            its callback functions are executed by the privileged manager.
 *                           \li \ref K_MK_AREA_UNPROTECTED : the handler is not protected, it can be manipulated by privileged or non-privileged tasks. Its callback functions are
 *                                                            executed by the non-privileged manager.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK           : the callback handler has been created.
 *         \li \ref K_MK_ERROR_PARAM  : the callback handler has not been created because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_MALLOC : the callback handler has not been created because the maximum number of handlers or event fields that can be allocated has been reached.
 *         \li \ref K_MK_ERROR_ISR    : the callback handler has not been created because this function has been executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT  : the callback handler has not been created because a non-privileged task cannot create a protected handler.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note Each handler consumes an event field. The constants \ref K_MK_SCHEDULER_MAX_NUMBER_OF_CALLBACK_HANDLERS and \ref K_MK_SCHEDULER_MAX_NUMBER_OF_EVENTS
 *       therefore define the maximum number of handlers that can be created.
 *
 */

T_mkCode mk_callback_createHandler ( T_mkCallbackHandler** p_mkHandler, uint32_t p_mkAreaType );

/**
 * @fn T_mkCode mk_callback_create ( T_mkCallbackHandler* p_mkHandler, uint32_t p_mkAreaType, T_mkCallback** p_mkCallback, T_mkAddr p_mkFunction );
 * @brief This function creates a callback function and references it in a handler.
 *
 * @param[in]  p_mkHandler   This parameter contains the address of a handler of type \ref T_mkCallbackHandler.
 * @param[in]  p_mkAreaType  This parameter contains the protection type of the callback function. The following constants can be used:
 *                           \li \ref K_MK_AREA_PROTECTED   : the callback function is protected, it cannot be manipulated by non-privileged tasks.
 *                           \li \ref K_MK_AREA_UNPROTECTED : the callback function is not protected, it can be manipulated by privileged or non-privileged tasks.
 * @param[out] p_mkCallback  This parameter contains the address of a pointer of type \ref T_mkCallback*.
 * @param[in]  p_mkFunction  This parameter contains the address of the function to execute. This function can declare up to six 32-bit parameters (\ref T_mkCallbackFunction).
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK           : the callback function has been created.
 *         \li \ref K_MK_ERROR_PARAM  : the callback function has not been created because at least one parameter is invalid or because the handler has been destroyed.
 *         \li \ref K_MK_ERROR_MALLOC : the callback function has not been created because the maximum number of callback functions of the handler (30) or the maximum number of functions
 *                                      that can be allocated has been reached.
 *         \li \ref K_MK_ERROR_ISR    : the callback function has not been created because this function has been executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT  : the callback function has not been created because a non-privileged task cannot create a protected function or reference a function in a protected handler.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note A handler can reference 30 callback functions at most. The \ref K_MK_SCHEDULER_MAX_NUMBER_OF_CALLBACK_FUNCTIONS constant defines the maximum number of callback functions
 *       that can be created, all handlers combined.
 * @note The execution level of the function (privileged or not) is that of the manager associated with the handler.
 *
 */

T_mkCode mk_callback_create ( T_mkCallbackHandler* p_mkHandler, uint32_t p_mkAreaType, T_mkCallback** p_mkCallback, T_mkAddr p_mkFunction );

/**
 * @fn T_mkCode mk_callback_deleteHandler ( T_mkCallbackHandler* p_mkCallbackHandler );
 * @brief This function destroys a callback handler as well as its event field.
 *
 * @param[in,out] p_mkCallbackHandler This parameter contains the address of a structure of type \ref T_mkCallbackHandler.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the callback handler has been destroyed.
 *         \li \ref K_MK_ERROR_PARAM : the callback handler has not been destroyed because the parameter is invalid or because it references at least one callback function.
 *         \li \ref K_MK_ERROR_ISR   : the callback handler has not been destroyed because the function has been executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT : the callback handler has not been destroyed because a non-privileged task cannot manipulate a protected handler.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The callback functions of the handler must be destroyed with the \ref mk_callback_delete function before the destruction of the handler.
 *
 * @warning When the handler is destroyed, the tasks blocked by the \ref mk_callback_wait function are woken up. They then return the \ref K_MK_ERROR_UNEXPECTED error.
 *
 */

T_mkCode mk_callback_deleteHandler ( T_mkCallbackHandler* p_mkCallbackHandler );

/**
 * @fn T_mkCode mk_callback_delete ( T_mkCallback* p_mkCallback );
 * @brief This function destroys a callback function and removes it from its handler. Its identifier can then be reallocated.
 *
 * @param[in,out] p_mkCallback This parameter contains the address of a structure of type \ref T_mkCallback.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the callback function has been destroyed.
 *         \li \ref K_MK_ERROR_PARAM : the callback function has not been destroyed because the parameter is invalid.
 *         \li \ref K_MK_ERROR_ISR   : the callback function has not been destroyed because the function has been executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT : the callback function has not been destroyed because a non-privileged task cannot manipulate a protected callback function.
 *
 * @note This function cannot be executed in an interrupt vector.
 *
 * @warning The kernel does not check whether the callback function is pending execution in the message box of a manager. It is therefore necessary to make sure that it has been
 *          executed before destroying it. Indeed, a callback function deleted and then recreated while its old message is still pending can be confused with the new one.
 *          Since the same memory location can be reused, the manager cannot distinguish the two instances. It will then execute the new function with the parameters of the old
 *          message and will set the identifier of the new function as if it had been triggered.
 *
 */

T_mkCode mk_callback_delete ( T_mkCallback* p_mkCallback );

/**
 * @fn T_mkCode mk_callback_trig ( T_mkCallback* p_mkCallback, T_mkCallbackParam* p_mkCallbackParam );
 * @brief This function sends a message to the manager of a callback function to trigger its execution.
 *
 * @param[in] p_mkCallback      This parameter contains the address of the callback function of type \ref T_mkCallback to execute.
 * @param[in] p_mkCallbackParam This parameter contains the address of a structure of type \ref T_mkCallbackParam containing the value of the six parameters of the function.
 *                              The parameters not used by the callback function can take the value \ref K_MK_NULL.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the execution request of the callback function has been sent to its manager.
 *         \li \ref K_MK_ERROR_PARAM : the execution request has not been sent because the callback function is invalid.
 *         \li \ref K_MK_ERROR_ISR   : the execution request has not been sent because the function has been executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT : the execution request has not been sent because a non-privileged task cannot manipulate a protected handler or function.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The content of the \ref T_mkCallbackParam structure is copied into the message box before the function returns. It can therefore be stored in a local variable.
 * @note When the message box of the manager is full, the task is blocked until a slot is freed. The total number of messages is defined by the \ref K_MK_CALLBACK_MESSAGES_NUMBER constant.
 * @note The callback functions of the same manager are executed in their order of arrival.
 *
 * @warning Only the values of the parameters are copied. The data they reference must remain valid until the callback function is executed.
 *
 */

T_mkCode mk_callback_trig ( T_mkCallback* p_mkCallback, T_mkCallbackParam* p_mkCallbackParam );

/**
 * @fn T_mkCode mk_callback_wait ( T_mkCallbackHandler* p_mkHandler, uint32_t p_mkIdentifiers, uint32_t* p_mkOutIdentifiers, uint32_t p_mkTimeout );
 * @brief This function waits for the execution of one or more callback functions of a handler. If the condition is not satisfied, the task can be blocked until the functions have been executed.
 *
 * @param[in] p_mkHandler         This parameter contains the address of a handler of type \ref T_mkCallbackHandler.
 * @param[in] p_mkIdentifiers     This parameter contains the identifiers of the expected callback functions combined with the control options. The following constants can be used:
 *                                \li \ref K_MK_EVENT_OR        : the condition is satisfied when at least one expected function has been executed.
 *                                \li \ref K_MK_EVENT_AND       : the condition is satisfied when all the expected functions have been executed.
 *                                \li \ref K_MK_EVENT_CLEAR     : the expected identifiers are reset when the condition is satisfied.
 *                                \li \ref K_MK_EVENT_NO_CLEAR  : the expected identifiers are not reset when the condition is satisfied.
 *
 * @param[out] p_mkOutIdentifiers This parameter contains the address of a variable storing the identifiers of the executed callback functions.
 * @param[in]  p_mkTimeout        This parameter contains the maximum blocking duration of the task. It can take the following values:
 *                                \li 0x0               : the function returns immediately if the condition is not satisfied.
 *                                \li 0x1 to 0xFFFFFFFE : the task is blocked for the specified duration (in multiples of ticks) as long as the condition is not satisfied.
 *                                \li 0xFFFFFFFF        : the task is blocked as long as the condition is not satisfied (the \ref K_MK_TASK_WAIT_FOREVER constant can be used).
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK            : the callback function(s) have been executed.
 *         \li \ref K_MK_ERROR_PARAM   : the execution of the callback functions has not been checked because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_TIMEOUT : one or more callback functions have not been executed within the allotted time.
 *         \li \ref K_MK_ERROR_ISR     : the execution of the callback functions has not been checked because the function has been executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT   : the execution of the callback functions has not been checked because a non-privileged task cannot manipulate a protected handler.
 *         \li \ref K_MK_ERROR_UNEXPECTED : the execution of the callback functions has not been checked because the handler has been destroyed while the task was blocked.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The event field of a handler being of MULTI type, several tasks can be waiting for the execution of the callback functions. In this situation, they are examined in decreasing order of priority.
 * @note A timeout does not cancel the execution of the callback functions.
 *
 */

T_mkCode mk_callback_wait ( T_mkCallbackHandler* p_mkHandler, uint32_t p_mkIdentifiers, uint32_t* p_mkOutIdentifiers, uint32_t p_mkTimeout );

/**
 *
 */

#endif