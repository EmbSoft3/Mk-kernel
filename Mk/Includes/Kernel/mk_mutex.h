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
* @file mk_mutex.h
* @brief Declaration of the public functions dedicated to mutexes.
* @date March 26, 2018
*
*/

#ifndef MK_MUTEX_H
#define MK_MUTEX_H

/**
 * @fn T_mkCode mk_mutex_create ( T_mkMutex** p_mkMutex, uint32_t p_mkAreaType );
 * @brief This function creates a mutex. The mutex token is available at creation.
 *
 * @param[out] p_mkMutex    Address of a pointer of type \ref T_mkMutex.
 * @param[in]  p_mkAreaType Type of the mutex. The possible values are the following:
 *                          \li \ref K_MK_AREA_PROTECTED   : the mutex is protected, it cannot be manipulated by unprivileged tasks.
 *                          \li \ref K_MK_AREA_UNPROTECTED : the mutex is not protected, it can be manipulated by privileged or unprivileged tasks.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK           : the mutex has been created.
 *         \li \ref K_MK_ERROR_PARAM  : the mutex has not been created because the parameter is invalid.
 *         \li \ref K_MK_ERROR_MALLOC : the mutex has not been created because the maximum number of mutexes that can be allocated has been reached.
 *         \li \ref K_MK_ERROR_ISR    : the mutex has not been created because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT  : the mutex has not been created because an unprivileged task cannot create a protected mutex.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The constant \ref K_MK_SCHEDULER_MAX_NUMBER_OF_MUTEX defines the maximum number of mutexes that can be created.
 *
 */

T_mkCode mk_mutex_create ( T_mkMutex** p_mkMutex, uint32_t p_mkAreaType );

/**
 * @fn T_mkCode mk_mutex_take ( T_mkMutex* p_mkMutex, uint32_t p_mkTick );
 * @brief This function takes the token of a mutex. If the token is not available, the task can be blocked until it is released.
 *        When the task obtains the mutex, it becomes its owner.
 *
 * @param[in,out] p_mkMutex Address of a structure of type \ref T_mkMutex.
 * @param[in]     p_mkTick  Maximum blocking duration of the task. The possible values are the following:
 *                          \li 0x0               : the function returns immediately if the token is not available.
 *                          \li 0x1 to 0xFFFFFFFE : the task is blocked for the specified duration (in multiples of ticks) as long as the token is not available.
 *                          \li 0xFFFFFFFF (\ref K_MK_TASK_WAIT_FOREVER) : the task is blocked as long as the token is not available.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK            : the mutex has been taken by the task.
 *         \li \ref K_MK_ERROR_PARAM   : the mutex has not been taken because the parameter is invalid.
 *         \li \ref K_MK_ERROR_TIMEOUT : the mutex has not been taken because it was not released within the allotted time.
 *         \li \ref K_MK_ERROR_ISR     : the mutex has not been taken because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_NESTED  : the mutex has not been taken because the calling task already owns a mutex.
 *         \li \ref K_MK_ERROR_RIGHT   : the mutex has not been taken because an unprivileged task cannot manipulate a protected mutex.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note When several tasks are blocked on the same mutex, ownership of the mutex is transferred to the highest-priority task.
 * @note When a task blocks, the owner of the mutex inherits its priority if it is higher than its own.
 *
 */

T_mkCode mk_mutex_take ( T_mkMutex* p_mkMutex, uint32_t p_mkTick );

/**
 * @fn T_mkCode mk_mutex_release ( T_mkMutex* p_mkMutex );
 * @brief This function releases the token of a mutex. If at least one task is waiting for the mutex, the highest-priority task is woken up
 *        and becomes its owner. The previous owner recovers its original priority.
 *
 * @param[in,out] p_mkMutex Address of a structure of type \ref T_mkMutex.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK            : the mutex has been released.
 *         \li \ref K_MK_ERROR_PARAM   : the mutex has not been released because the parameter is invalid.
 *         \li \ref K_MK_ERROR_TIMEOUT : the mutex has not been released because the calling task does not own the mutex.
 *         \li \ref K_MK_ERROR_ISR     : the mutex has not been released because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT   : the mutex has not been released because an unprivileged task cannot manipulate a protected mutex.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note Only the owner task can release the mutex.
 *
 */

T_mkCode mk_mutex_release ( T_mkMutex* p_mkMutex );

/**
 * @fn T_mkCode mk_mutex_delete ( T_mkMutex* p_mkMutex );
 * @brief This function destroys a mutex.
 *
 * @param[in,out] p_mkMutex Address of a structure of type \ref T_mkMutex*.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the mutex has been destroyed.
 *         \li \ref K_MK_ERROR_PARAM : the mutex has not been destroyed because the parameter is invalid or the mutex is locked.
 *         \li \ref K_MK_ERROR_ISR   : the mutex has not been destroyed because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT : the mutex has not been destroyed because an unprivileged task cannot manipulate a protected mutex.
 *
 * @note A locked mutex cannot be destroyed. Therefore, no task can be blocked on a deleted mutex.
 * @note This function cannot be executed in an interrupt vector.
 *
 */

T_mkCode mk_mutex_delete ( T_mkMutex* p_mkMutex );

/**
 *
 */

#endif