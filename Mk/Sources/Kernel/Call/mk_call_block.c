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
* @file mk_call_block.c
* @brief Definition of the mk_call_block function.
* @date June 30, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_block ( T_mkSVCObject* p_mkObject, uint32_t p_mkType, uint32_t p_mkStatus )
{
   /* Retrieve the next task state */
   uint32_t l_state = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_NEXT_STATE ];

   /* Retrieve the current task pointer */
   T_mkTask* l_task = ( T_mkTask* ) p_mkObject->data [ K_MK_OFFSET_TASK_CURRENT ];
   
   /* This function is executed when a task fails to obtain a synchronization object. */
   /* It results in blocking, which may be timed or not. */
   /* This function must not be executed from an interrupt vector. */

   /* Update the state of the current task */
   l_task->attribute.state = K_MK_STATE_BLOCKED;

   /* Write the address of the synchronization object */
   l_task->synchro.object = p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ];

   /* Configure the timeout attributes */
   l_task->tick.count = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_TICK ];
   l_task->tick.timeout = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_TIMEOUT ];

   /* Remove the current task from the list of tasks ready to be executed */
   mk_list_remove ( &g_mkScheduler.readyList [ l_task->attribute.currentPriority ], l_task, K_MK_LIST_TASK );

   /* Modify the priority level if necessary */
   mk_call_decreasePriority ( &g_mkScheduler.readyList [ l_task->attribute.currentPriority ], l_task->attribute.currentPriority );

   /* Add the current task to the list of blocked tasks */
   mk_list_addPriority ( ( T_mkList* ) ( ( T_mkAddr* ) l_task->synchro.object + 3 ), l_task );

   /* If the synchronization object is a mailbox and if the task must be */
   /* suspended following the message transmission */
   if ( ( p_mkType == K_MK_ID_MAIL ) && ( l_state == K_MK_STATE_SUSPENDED ) )
   {
      /* Update the state of the current task */
      l_task->attribute.state |= K_MK_STATE_SUSPENDED;
   }

   else
   {
      /* Do nothing */
   }

   /* If the task is blocked for a specific duration */
   if ( l_task->tick.count != K_MK_TASK_WAIT_FOREVER )
   {
      /* Update the state of the current task */
      l_task->attribute.state |= K_MK_STATE_DELAYED;

      /* Add the current task to the list of delayed tasks */
      mk_list_addTimeout ( &g_mkScheduler.delayList, l_task );
   }

   else
   {
      /* Do nothing */
   }

   /* If the synchronization object is a mutex, priority inheritance may be necessary */
   mk_call_inherit ( l_task );

   /* Trigger a context switch */
   mk_scheduler_pend ( p_mkStatus );

   return;
}