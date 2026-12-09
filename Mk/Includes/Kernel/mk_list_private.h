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
* @file mk_list_private.h
* @brief Declaration of the private functions dedicated to the kernel linked lists.
* @date March 6, 2018
*
*/

#ifndef MK_LIST_PRIVATE_H
#define MK_LIST_PRIVATE_H

/**
 * @fn void mk_list_init ( T_mkList* p_mkList );
 * @brief This function initializes a list of type \ref T_mkList.\n
 *        The type \ref T_mkList contains a doubly linked list looped back on itself.
 *
 * @param[in,out] p_mkList Address of a list of type \ref T_mkList.
 *
 * @return Not applicable.
 *
 */

void mk_list_init ( T_mkList* p_mkList );

/**
 * @fn void mk_list_switch ( T_mkList* p_mkList, T_mkTask* p_mkTask );
 * @brief This function updates the current pointer of a list of type \ref T_mkList.\n
 *        The current pointer takes the value p_mkTask->next [ K_MK_LIST_TASK ].
 *
 * @param[in,out] p_mkList Address of a list of type \ref T_mkList.
 * @param[in]     p_mkTask Address of a task of type \ref T_mkTask.
 *
 * @return Not applicable.
 *
 */

void mk_list_switch ( T_mkList* p_mkList, T_mkTask* p_mkTask );

/**
 * @fn void mk_list_add ( T_mkList* p_mkList, T_mkTask* p_mkTask );
 * @brief This function adds a task of type \ref T_mkTask to a list of type \ref T_mkList.
 *        The position of the task depends on the position of the current pointer. The task is
 *        always added upstream of it.
 *
 * @param[in,out] p_mkList Address of a list of type \ref T_mkList.
 * @param[in,out] p_mkTask Address of a task of type \ref T_mkTask.
 *
 * @return Not applicable.
 *
 */

void mk_list_add ( T_mkList* p_mkList, T_mkTask* p_mkTask );

/**
 * @fn void mk_list_addTimeout ( T_mkList* p_mkList, T_mkTask* p_mkTask );
 * @brief This function adds a task of type \ref T_mkTask to a list of type \ref T_mkList.
 *        The position of the task depends on the value of the timeout. The tasks with the lowest
 *        timeout are always at the beginning of the list.
 *
 * @param[in,out] p_mkList Address of a list of type \ref T_mkList.
 * @param[in,out] p_mkTask Address of a task of type \ref T_mkTask.
 *
 * @return Not applicable.
 *
 */

void mk_list_addTimeout ( T_mkList* p_mkList, T_mkTask* p_mkTask );

/**
 * @fn void mk_list_addPriority ( T_mkList* p_mkList, T_mkTask* p_mkTask );
 * @brief This function adds a task of type \ref T_mkTask to a list of type \ref T_mkList.
 *        The position of the task depends on the value of the current priority. The task with the
 *        highest priority is always at the beginning of the list.
 *
 * @param[in,out] p_mkList Address of a list of type \ref T_mkList.
 * @param[in,out] p_mkTask Address of a task of type \ref T_mkTask.
 *
 * @return Not applicable.
 *
 */

void mk_list_addPriority ( T_mkList* p_mkList, T_mkTask* p_mkTask );

/**
 * @fn void mk_list_remove ( T_mkList* p_mkList, T_mkTask* p_mkTask, uint32_t p_mkOffset );
 * @brief This function removes a task of type \ref T_mkTask from a list of type \ref T_mkList.
 *
 * @param[in,out] p_mkList   Address of a list of type \ref T_mkList.
 * @param[in,out] p_mkTask   Address of a task of type \ref T_mkTask.
 * @param[in]     p_mkOffset Index of the list on which the operation must be performed.\n
 *                           The constants \ref K_MK_LIST_TASK and \ref K_MK_LIST_SYNC can be
 *                           used.
 * @return Not applicable.
 *
 */

void mk_list_remove ( T_mkList* p_mkList, T_mkTask* p_mkTask, uint32_t p_mkOffset );

/**
 *
 */

#endif