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
* @file mk_semaphore.h
* @brief Declaration of the public functions dedicated to semaphores.
* @date May 6, 2018
*
*/

#ifndef MK_SEMAPHORE_H
#define MK_SEMAPHORE_H

/**
 * @fn T_mkCode mk_semaphore_create ( T_mkSemaphore** p_mkSemaphore, uint32_t p_mkAreaType, uint32_t p_mkTokenNumber, uint32_t p_mkInitialTokenNumber );
 * @brief This function creates a semaphore.
 *
 * @param[out] p_mkSemaphore          Address of a pointer of type \ref T_mkSemaphore*.
 * @param[in]  p_mkAreaType           Type of the semaphore. The possible values are the following:
 *                                    \li \ref K_MK_AREA_PROTECTED   : the semaphore is protected, it cannot be manipulated by unprivileged tasks.
 *                                    \li \ref K_MK_AREA_UNPROTECTED : the semaphore is not protected, it can be manipulated by privileged or unprivileged tasks.
 * @param[in]  p_mkTokenNumber        Total number of tokens of the semaphore. This parameter cannot be null.
 * @param[in]  p_mkInitialTokenNumber Number of unavailable tokens when the semaphore is created. This parameter must be less than or equal to 'p_mkTokenNumber'.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK           : the semaphore has been created.
 *         \li \ref K_MK_ERROR_PARAM  : the semaphore has not been created because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_MALLOC : the semaphore has not been created because the maximum number of semaphores that can be allocated has been reached.
 *         \li \ref K_MK_ERROR_ISR    : the semaphore has not been created because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT  : the semaphore has not been created because an unprivileged task cannot create a protected semaphore.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The constant \ref K_MK_SCHEDULER_MAX_NUMBER_OF_SEMAPHORES defines the maximum number of semaphores that can be created.
 *
 */

T_mkCode mk_semaphore_create ( T_mkSemaphore** p_mkSemaphore, uint32_t p_mkAreaType, uint32_t p_mkTokenNumber, uint32_t p_mkInitialTokenNumber );

/**
 * @fn T_mkCode mk_semaphore_take ( T_mkSemaphore* p_mkSemaphore, uint32_t p_mkTick );
 * @brief This function takes a token from a semaphore. If no token is available, the task can be blocked until a token is released.
 *
 * @param[in,out] p_mkSemaphore Address of a structure of type \ref T_mkSemaphore.
 * @param[in]     p_mkTick      Maximum blocking duration of the task. The possible values are the following:
 *                              \li 0x0              : the function returns immediately if no token is available.
 *                              \li 0x1 to 0xFFFFFFFE : the task is blocked for the specified duration (in multiples of ticks) as long as no token is available.
 *                              \li 0xFFFFFFFF       : the task is blocked as long as no token is available (the constant \ref K_MK_TASK_WAIT_FOREVER can be used).
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK               : a token has been taken by the task.
 *         \li \ref K_MK_ERROR_PARAM      : no token has been taken because the parameter is invalid.
 *         \li \ref K_MK_ERROR_TIMEOUT    : no token has been taken because no token was released within the allotted time.
 *         \li \ref K_MK_ERROR_ISR        : no token has been taken because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT      : no token has been taken because an unprivileged task cannot manipulate a protected semaphore.
 *         \li \ref K_MK_ERROR_UNEXPECTED : no token has been taken because the semaphore was destroyed while the task was blocked.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note When several tasks are blocked on the same semaphore, the released token is assigned to the highest-priority task.
 *
 */

T_mkCode mk_semaphore_take ( T_mkSemaphore* p_mkSemaphore, uint32_t p_mkTick );

/**
 * @fn T_mkCode mk_semaphore_release ( T_mkSemaphore* p_mkSemaphore );
 * @brief This function releases a token of a semaphore. If at least one task is waiting for the semaphore, the highest-priority task is woken up
 *        and the token is assigned to it.
 *
 * @param[in,out] p_mkSemaphore Address of a structure of type \ref T_mkSemaphore.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK            : a token has been released.
 *         \li \ref K_MK_ERROR_PARAM   : no token has been released because the parameter is invalid.
 *         \li \ref K_MK_ERROR_TIMEOUT : no token has been released because the semaphore has already released all of its tokens.
 *         \li \ref K_MK_ERROR_RIGHT   : no token has been released because an unprivileged task cannot manipulate a protected semaphore.
 *
 * @note This function can be executed in an interrupt vector.
 * @note This function can release a token that was not taken by the calling task.
 *
 * @warning This function enters a critical section when it is executed from an interrupt vector. It temporarily masks the interrupts whose numerical priority
 *          is greater than or equal to \ref K_MK_SCHEDULER_MASK_PRIORITY. The mask is automatically released before exiting.
 *
 */

T_mkCode mk_semaphore_release ( T_mkSemaphore* p_mkSemaphore );

/**
 * @fn T_mkCode mk_semaphore_delete ( T_mkSemaphore* p_mkSemaphore );
 * @brief This function destroys a semaphore.
 *
 * @param[in,out] p_mkSemaphore Address of a structure of type \ref T_mkSemaphore.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the semaphore has been destroyed.
 *         \li \ref K_MK_ERROR_PARAM : the semaphore has not been destroyed because the parameter is invalid.
 *         \li \ref K_MK_ERROR_ISR   : the semaphore has not been destroyed because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT : the semaphore has not been destroyed because an unprivileged task cannot manipulate a protected semaphore.
 *
 * @note This function cannot be executed in an interrupt vector.
 *
 * @warning When the semaphore is destroyed, the tasks blocked by the function \ref mk_semaphore_take are woken up. They then return the error \ref K_MK_ERROR_UNEXPECTED.
 *
 */

T_mkCode mk_semaphore_delete ( T_mkSemaphore* p_mkSemaphore );

/**
 *
 */

#endif