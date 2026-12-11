/**
*
* @copyright Copyright (C) 2024-2026 RENARD Mathieu. All rights reserved.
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
* @file mk_call_wakeTask.c
* @brief Definition of the mk_call_wakeTask function.
* @date March 17, 2024
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_wakeTask ( T_mkList* p_mkList, T_mkTask* p_mkTask, uint32_t p_mkStatus )
{
   /* If the task has been delayed */
   if ( ( p_mkTask->attribute.state & K_MK_STATE_DELAYED ) == K_MK_STATE_DELAYED )
   {
     /* Remove the task from the delayed list */
     mk_list_remove ( &g_mkScheduler.delayList, p_mkTask, K_MK_LIST_TASK );
   }

   else
   {
     /* Do nothing */
   }

   /* Add the task to the list of tasks ready to be executed */
   mk_list_add ( &g_mkScheduler.readyList [ p_mkTask->attribute.currentPriority ], p_mkTask );

   /* Update the priority level */
   mk_call_increasePriority ( p_mkTask->attribute.currentPriority );

   /* Remove the task from the list of blocked tasks */
   mk_list_remove ( p_mkList, p_mkTask, K_MK_LIST_SYNC );

   /* Update the state of the task */
   p_mkTask->attribute.state = K_MK_STATE_READY;

   /* If the priority of the woken task is higher than that of the current task */
   if ( p_mkTask->attribute.currentPriority > g_mkScheduler.currentTask->attribute.currentPriority )
   {
     /* Trigger a context switch */
     mk_scheduler_pend ( p_mkStatus );
   }

   else
   {
     /* Do nothing */
   }

   return;
}