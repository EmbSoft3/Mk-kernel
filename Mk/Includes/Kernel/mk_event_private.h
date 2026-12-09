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
* @file mk_event_private.h
* @brief Declaration of the private functions dedicated to the event fields.
* @date June 24, 2018
*
*/

#ifndef MK_EVENT_PRIVATE
#define MK_EVENT_PRIVATE

/**
 * @fn void mk_event_raz ( T_mkTask* p_mkUnused1, T_mkEvent* p_mkEvent, uint32_t p_mkFlag, T_mkAddr p_mkUnused2, uint32_t p_mkUnused3 );
 * @brief This function resets the value of an event field.
 *
 * @param[in]  p_mkUnused1 This parameter is not used but exists for the uniformity of the synchronization objects.
 * @param[out] p_mkEvent   This parameter contains the address of a synchronization object of type \ref T_mkEvent.
 * @param[in]  p_mkFlag    This parameter contains the mask of the events to be reset.
 * @param[in]  p_mkUnused2 This parameter is not used but exists for the uniformity of the synchronization objects.
 * @param[in]  p_mkUnused3 This parameter is not used but exists for the uniformity of the synchronization objects.
 *
 * @return This function unconditionally returns the code \ref K_MK_SYNC_OK.
 *
 */

uint32_t mk_event_raz ( T_mkTask* p_mkUnused1, T_mkEvent* p_mkEvent, uint32_t p_mkFlag, uint32_t p_mkUnused2, uint32_t p_mkUnused3 );

/**
 * @fn uint32_t mk_event_write ( T_mkTask* p_mkUnused1, T_mkEvent* p_mkEvent, uint32_t p_mkFlag, T_mkAddr p_mkUnused2, uint32_t p_mkUnused3 );
 * @brief This function updates the value of an event field.
 *
 * @param[in]  p_mkUnused1 This parameter is not used but exists for the uniformity of the synchronization objects.
 * @param[out] p_mkEvent   This parameter contains the address of a synchronization object of type \ref T_mkEvent.
 * @param[in]  p_mkFlag    This parameter contains the value of the events to be set to logic level "1".
 * @param[in]  p_mkUnused2 This parameter is not used but exists for the uniformity of the synchronization objects.
 * @param[in]  p_mkUnused3 This parameter is not used but exists for the uniformity of the synchronization objects.
 *
 * @return This function unconditionally returns the code \ref K_MK_SYNC_OK.
 *
 */

uint32_t mk_event_write ( T_mkTask* p_mkUnused1, T_mkEvent* p_mkEvent, uint32_t p_mkFlag, uint32_t p_mkUnused2, uint32_t p_mkUnused3 );

/**
 * @fn uint32_t mk_event_read ( T_mkTask* p_mkTask, T_mkEvent* p_mkEvent, uint32_t p_mkUnused1, uint32_t p_mkUnused2, uint32_t p_mkUnused3 );
 * @brief This function compares the value of the event field with the event register of a task.
 *
 * @param[in,out] p_mkTask    This parameter contains the address of the task waiting for one or more events to be set.
 * @param[in,out] p_mkEvent   This parameter contains the address of a synchronization object of type \ref T_mkEvent.
 * @param[in]     p_mkUnused1 This parameter is not used but exists for the uniformity of the synchronization objects.
 * @param[in]     p_mkUnused2 This parameter is not used but exists for the uniformity of the synchronization objects.
 * @param[in]     p_mkUnused3 This parameter is not used but exists for the uniformity of the synchronization objects.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_SYNC_OK : the comparison of the event field with the event register indicates that all
 *                                 the events expected by the task are set.
 *         \li \ref K_MK_SYNC_KO : the comparison of the event field with the event register indicates that not all
 *                                 the events expected by the task are set.
 */

uint32_t mk_event_read ( T_mkTask* p_mkTask, T_mkEvent* p_mkEvent, uint32_t p_mkUnused1, uint32_t p_mkUnused2, uint32_t p_mkUnused3 );

/**
 * @fn uint32_t mk_event_check ( T_mkTask* p_mkTask, T_mkEvent* p_mkEvent, uint32_t p_mkUnused1, uint32_t p_mkUnused2, uint32_t p_mkUnused3 );
 * @brief This function compares the value of the event field with the event register of a task.
 *        Unlike the \ref mk_event_read function, this function does not return a KO result if the comparison
 *        indicates that not all the events expected by the task are set.
 *
 * @param[in,out] p_mkTask    This parameter contains the address of the task waiting for one or more events to be set.
 * @param[in,out] p_mkEvent   This parameter contains the address of a synchronization object of type \ref T_mkEvent.
 * @param[in]     p_mkUnused1 This parameter is not used but exists for the uniformity of the synchronization objects.
 * @param[in]     p_mkUnused2 This parameter is not used but exists for the uniformity of the synchronization objects.
 * @param[in]     p_mkUnused3 This parameter is not used but exists for the uniformity of the synchronization objects.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_SYNC_OK    : the comparison of the event field with the event register indicates that all
 *                                    the events expected by the task are set.
 *         \li \ref K_MK_SYNC_INHIB : the comparison of the event field with the event register indicates that not all
 *                                    the events expected by the task are set.
 */

uint32_t mk_event_check ( T_mkTask* p_mkTask, T_mkEvent* p_mkEvent, uint32_t p_mkUnused1, uint32_t p_mkUnused2, uint32_t p_mkUnused3 );

/**
 * @fn uint32_t mk_event_modify ( T_mkTask* p_mkTask, T_mkEvent* p_mkEvent, uint32_t p_mkFlag, uint32_t p_mkUnused1, uint32_t p_mkUnused2 );
 * @brief This function modifies the event register of the task and then compares the value of the event field with the
 *        new value of this register.
 * @param[in,out] p_mkTask    This parameter contains the address of the task waiting for one or more events to be set.
 * @param[in,out] p_mkEvent   This parameter contains the address of a synchronization object of type \ref T_mkEvent.
 * @param[in]     p_mkFlag    This parameter contains the new value to apply to the event register of the task.
 * @param[in]     p_mkUnused1 This parameter is not used but exists for the uniformity of the synchronization objects.
 * @param[in]     p_mkUnused2 This parameter is not used but exists for the uniformity of the synchronization objects.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_SYNC_OK : the comparison of the event field with the event register indicates that all
 *                                 the events expected by the task are set.
 *         \li \ref K_MK_SYNC_KO : the comparison of the event field with the event register indicates that not all
 *                                 the events expected by the task are set.
 */

uint32_t mk_event_modify ( T_mkTask* p_mkTask, T_mkEvent* p_mkEvent, uint32_t p_mkFlag, uint32_t p_mkUnused1, uint32_t p_mkUnused2 );

/**
 *
 */

#endif