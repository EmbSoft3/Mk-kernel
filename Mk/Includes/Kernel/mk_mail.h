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
* @file mk_mail.h
* @brief Declaration of the public functions dedicated to mailboxes.
* @date May 12, 2018
*
*/

#ifndef MK_MAIL_H
#define MK_MAIL_H

/**
 * @fn T_mkCode mk_mail_create ( T_mkMail** p_mkMail, uint32_t p_mkAreaType, T_mkPoolArea* p_mkMsgArea, uint32_t p_mkMsgSize, uint32_t p_mkMsgNumber );
 * @brief This function creates a mailbox.
 *
 * @param[out] p_mkMail      Address of a pointer of type \ref T_mkMail*.
 * @param[in]  p_mkAreaType  Type of the mailbox. The possible values are the following:
 *                           \li \ref K_MK_AREA_PROTECTED   : the mailbox is protected, it cannot be manipulated by unprivileged tasks.
 *                           \li \ref K_MK_AREA_UNPROTECTED : the mailbox is not protected, it can be manipulated by privileged or unprivileged tasks.
 * @param[in]  p_mkMsgArea   Address of a structure of type \ref T_mkPoolArea.
 * @param[in]  p_mkMsgSize   Size of a message (in multiples of 32-bit words).
 * @param[in]  p_mkMsgNumber Number of messages of the mailbox.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK           : the mailbox has been created.
 *         \li \ref K_MK_ERROR_PARAM  : the mailbox has not been created because at least one parameter is invalid or because the size of the memory area p_mkMsgArea is insufficient.
 *         \li \ref K_MK_ERROR_MALLOC : the mailbox has not been created because the maximum number of mailboxes or the maximum number of messages (items) that can be allocated has been reached.
 *         \li \ref K_MK_ERROR_ISR    : the mailbox has not been created because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT  : the mailbox has not been created because an unprivileged task cannot create a mailbox located in a privileged buffer or create a protected mailbox.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The size of the mailbox buffer is configured with the function \ref mk_pool_initArea. It must be at least equal to p_mkMsgNumber x p_mkMsgSize 32-bit words.
 * @note The memory reserved in the \ref T_mkPoolArea structure is never returned, even after the mailbox is deleted. It cannot be reused to create new mailboxes.
 * @note The constants \ref K_MK_SCHEDULER_MAX_NUMBER_OF_MAILS and \ref K_MK_SCHEDULER_MAX_NUMBER_OF_ITEMS define the maximum number of mailboxes and the maximum number of messages that can be created.
 *
 */

T_mkCode mk_mail_create ( T_mkMail** p_mkMail, uint32_t p_mkAreaType, T_mkPoolArea* p_mkMsgArea, uint32_t p_mkMsgSize, uint32_t p_mkMsgNumber );

/**
 * @fn T_mkCode mk_mail_post ( T_mkMail* p_mkMail, T_mkAddr p_mkMessage, uint32_t p_mkState, uint32_t p_mkTick );
 * @brief This function posts a message in a mailbox. The content of the message is copied into the memory space of the mailbox.
 *
 * @param[in,out] p_mkMail    Address of a structure of type \ref T_mkMail.
 * @param[in]     p_mkMessage Address of the message to post.
 * @param[in]     p_mkState   State of the task following the writing of the message (modified only if the write succeeds):
 *                            \li \ref K_MK_STATE_READY     : the task remains ready to run.
 *                            \li \ref K_MK_STATE_SUSPENDED : the task is suspended.
 * @param[in]     p_mkTick    Maximum blocking duration of the task. The possible values are the following:
 *                            \li 0x0               : the function returns immediately if no slot is available.
 *                            \li 0x1 to 0xFFFFFFFE : the task is blocked for the specified duration (in multiples of ticks) as long as the message has not been written.
 *                            \li 0xFFFFFFFF (\ref K_MK_TASK_WAIT_FOREVER) : the task is blocked as long as the message has not been written.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK               : the message has been posted.
 *         \li \ref K_MK_ERROR_PARAM      : the message has not been posted because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_TIMEOUT    : the message has not been posted because no slot was released within the allotted time.
 *         \li \ref K_MK_ERROR_ISR        : the message has not been posted because the function was executed in an interrupt vector with a non-zero timeout or an invalid state.
 *         \li \ref K_MK_ERROR_RIGHT      : the message has not been posted because an unprivileged task cannot manipulate a protected mailbox.
 *         \li \ref K_MK_ERROR_UNEXPECTED : the message has not been posted because the mailbox was destroyed while the task was blocked.
 *
 * @note This function can be executed in an interrupt vector.
 * @note The tasks blocked waiting for a free slot in the mailbox are sorted by priority. If several tasks are waiting for a slot, the highest-priority task is woken up first.
 * @note When this function is executed in an interrupt vector, the parameter p_mkState must take the value \ref K_MK_STATE_READY and the parameter p_mkTick the value 0.
 *
 * @warning The size of the source buffer containing the message to post must be at least equal to the size of a message of the mailbox.
 * @warning This function enters a critical section when it is executed from an interrupt vector. It temporarily masks the interrupts whose numerical priority
 *          is greater than or equal to \ref K_MK_SCHEDULER_MASK_PRIORITY. The mask is automatically released before exiting.
 *
 */

T_mkCode mk_mail_post ( T_mkMail* p_mkMail, T_mkAddr p_mkMessage, uint32_t p_mkState, uint32_t p_mkTick );

/**
 * @fn T_mkCode mk_mail_pend ( T_mkTask** p_mkTask, T_mkMail* p_mkMail, T_mkAddr p_mkMessage, uint32_t p_mkTick );
 * @brief This function reads a message from a mailbox. The content of the message is fully copied into the user memory space.
 *
 * @param[out]    p_mkTask    Address of the task that posted the message. This parameter is optional and can take the value \ref K_MK_NULL.
 * @param[in,out] p_mkMail    Address of a structure of type \ref T_mkMail.
 * @param[in]     p_mkMessage Address of the destination buffer where the message read must be copied.
 * @param[in]     p_mkTick    Maximum blocking duration of the task. The possible values are the following:
 *                            \li 0x0               : the function returns immediately if no message is available.
 *                            \li 0x1 to 0xFFFFFFFE : the task is blocked for the specified duration (in multiples of ticks) as long as no message is available.
 *                            \li 0xFFFFFFFF (\ref K_MK_TASK_WAIT_FOREVER) : the task is blocked as long as no message is available.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK               : the message has been copied to the address p_mkMessage.
 *         \li \ref K_MK_ERROR_PARAM      : no message has been read because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_TIMEOUT    : no message has been read because no message was posted within the allotted time.
 *         \li \ref K_MK_ERROR_ISR        : no message has been read because the function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT      : no message has been read because an unprivileged task cannot manipulate a protected mailbox.
 *         \li \ref K_MK_ERROR_UNEXPECTED : no message has been read because the mailbox was destroyed while the task was blocked.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The tasks blocked waiting for a message are sorted by priority. If several tasks are waiting for a message, the highest-priority task is woken up first.
 * @note The parameter p_mkTask takes the value \ref K_MK_NULL when the message read was posted from an interrupt vector.
 *
 * @warning The destination buffer must have a size at least equal to that of the messages of the mailbox.
 *
 */

T_mkCode mk_mail_pend ( T_mkTask** p_mkTask, T_mkMail* p_mkMail, T_mkAddr p_mkMessage, uint32_t p_mkTick );

/**
 * @fn T_mkCode mk_mail_delete ( T_mkMail* p_mkMail );
 * @brief This function destroys a mailbox.
 *
 * @param[in,out] p_mkMail Address of a structure of type \ref T_mkMail.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the mailbox has been destroyed.
 *         \li \ref K_MK_ERROR_PARAM : the mailbox has not been destroyed because the parameter is invalid.
 *         \li \ref K_MK_ERROR_ISR   : the mailbox has not been destroyed because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT : the mailbox has not been destroyed because an unprivileged task cannot manipulate a protected mailbox.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The memory reserved in the \ref T_mkPoolArea structure when the mailbox was created is not returned.
 *
 * @warning When the mailbox is destroyed, the tasks blocked by the functions \ref mk_mail_post and \ref mk_mail_pend are woken up. They then return the error \ref K_MK_ERROR_UNEXPECTED.
 *          The tasks that had requested their suspension after sending the message are restarted.
 * @warning After the mailbox is destroyed, the unread messages are lost.
 *
 */

T_mkCode mk_mail_delete ( T_mkMail* p_mkMail );

/**
 *
 */

#endif