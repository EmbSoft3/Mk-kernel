/**
*
* @copyright Copyright (C) 2018 RENARD Mathieu. All rights reserved.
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
* @file mk_mutex_private.h
* @brief Declaration of the private functions dedicated to mutexes.
* @date June 20, 2018
*
*/

#ifndef MK_MUTEX_PRIVATE_H
#define MK_MUTEX_PRIVATE_H

/**
 * @fn uint32_t mk_mutex_lock ( T_mkTask* p_mkTask, T_mkMutex* p_mkMutex, T_mkAddr p_mkUnused1, T_mkAddr p_mkUnused2, uint32_t p_mkUnused3 );
 * @brief This function locks the token of a mutex.
 *
 * @param[in,out] p_mkTask    Address of the task that wants to lock a mutex.
 *                            This task becomes the owner of the mutex if it is available.
 * @param[in,out] p_mkMutex   Address of a mutex of type \ref T_mkMutex.
 * @param[in]     p_mkUnused1 This parameter is not used but exists to preserve the uniformity of the synchronization objects.
 * @param[in]     p_mkUnused2 This parameter is not used but exists to preserve the uniformity of the synchronization objects.
 * @param[in]     p_mkUnused3 This parameter is not used but exists to preserve the uniformity of the synchronization objects.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_SYNC_OK : the mutex has been locked by the task.
 *         \li \ref K_MK_SYNC_KO : the mutex has not been locked by the task.
 */

uint32_t mk_mutex_lock ( T_mkTask* p_mkTask, T_mkMutex* p_mkMutex, T_mkAddr p_mkUnused1, T_mkAddr p_mkUnused2, uint32_t p_mkUnused3 );

/**
 * @fn uint32_t mk_mutex_unlock ( T_mkTask* p_mkUnused1, T_mkMutex* p_mkMutex, T_mkAddr p_mkUnused2, T_mkAddr p_mkUnused3, uint32_t p_mkUnused4 );
 * @brief This function unlocks the token of a mutex.
 *
 * @param[in]     p_mkUnused1 This parameter is not used but exists to preserve the uniformity of the synchronization objects.
 * @param[in,out] p_mkMutex   Address of a mutex of type \ref T_mkMutex.
 * @param[in]     p_mkUnused2 This parameter is not used but exists to preserve the uniformity of the synchronization objects.
 * @param[in]     p_mkUnused3 This parameter is not used but exists to preserve the uniformity of the synchronization objects.
 * @param[in]     p_mkUnused4 This parameter is not used but exists to preserve the uniformity of the synchronization objects.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_SYNC_OK : the mutex has been unlocked.
 *         \li \ref K_MK_SYNC_KO : the mutex has not been unlocked.
 */

uint32_t mk_mutex_unlock ( T_mkTask* p_mkUnused1, T_mkMutex* p_mkMutex, T_mkAddr p_mkUnused2, T_mkAddr p_mkUnused3, uint32_t p_mkUnused4 );

/**
 *
 */

#endif