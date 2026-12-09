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
* @file mk_mail_private.h
* @brief Declaration of the private functions dedicated to mailboxes.
* @date June 19, 2018
*
*/

#ifndef MK_MAIL_PRIVATE_H
#define MK_MAIL_PRIVATE_H

/**
 * @fn uint32_t mk_mail_set ( T_mkTask* p_mkTask, T_mkMailSynchro* p_mkPoster, T_mkMail* p_mkMail, T_mkAddr p_mkMessage, uint32_t p_mkStatus );
 * @brief This function writes a message into a mailbox.
 *
 * @param[in,out] p_mkTask    Address of the task that wants to write the message.
 *                            It is equal to the value \ref K_MK_NULL if this function is called from an interrupt vector.
 * @param[in]     p_mkPoster  Address of the write handler of the mailbox.
 * @param[in,out] p_mkMail    Address of the mailbox.
 * @param[in]     p_mkMessage Address of the message to write.
 * @param[in]     p_mkStatus  Flag used to determine whether the system call was made
 *                            from an interrupt vector.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_SYNC_OK    : the message has been posted in the mailbox.
 *         \li \ref K_MK_SYNC_KO    : the message has not been posted in the mailbox.
 *         \li \ref K_MK_SYNC_RIGHT : the message has not been posted due to a permissions problem.
 */

uint32_t mk_mail_set ( T_mkTask* p_mkTask, T_mkMailSynchro* p_mkPoster, T_mkMail* p_mkMail, T_mkAddr p_mkMessage, uint32_t p_mkStatus );

/**
 * @fn uint32_t mk_mail_get ( T_mkTask* p_mkTask, T_mkMailSynchro* p_mkPender, T_mkMail* p_mkMail, T_mkAddr p_mkMessage, uint32_t p_mkStatus );
 * @brief This function reads a message from a mailbox.
 *
 * @param[in,out] p_mkTask    Address of the task that wants to read the message.
 * @param[in]     p_mkPender  Address of the read handler of the mailbox.
 * @param[in,out] p_mkMail    Address of the mailbox.
 * @param[out]    p_mkMessage Address of the message to read.
 * @param[in]     p_mkStatus  Flag used to determine whether the system call was made
 *                            from an interrupt vector (1) or not (0).
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_SYNC_OK    : the message has been read.
 *         \li \ref K_MK_SYNC_KO    : the message has not been read.
 *         \li \ref K_MK_SYNC_RIGHT : the message has not been read due to a permissions problem.
 */

uint32_t mk_mail_get ( T_mkTask* p_mkTask, T_mkMailSynchro* p_mkPender, T_mkMail* p_mkMail, T_mkAddr p_mkMessage, uint32_t p_mkStatus );

/**
 *
 */

#endif