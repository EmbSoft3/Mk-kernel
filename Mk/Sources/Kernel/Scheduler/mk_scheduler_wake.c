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
* @file mk_scheduler_wake.c
* @brief Definition of the mk_scheduler_wake function.
* @date June 30, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_wake_clearSynchronisation ( T_mkTask* p_mkTask, T_mkAddr* p_mkType )
{
   /* This function run when a task does not acquire the synchronization object */
   /* before the timeout expires. */

   /* Retrieve the synchronization object type */
   uint32_t l_type = mk_call_type ( p_mkType ) & ( uint32_t ) ( ~K_MK_AREA_PROTECTED );

   /* Check if the synchronization object is a mutex */
   if ( l_type == K_MK_ID_MUTEX )
   {
      /* Clear the mutex object reference on the task */
      p_mkTask->synchro.mutex = K_MK_NULL;
   }

   else
   {
      /* Do nothing */
   }

   /* Clear the synchronization object reference on the task */
   p_mkTask->synchro.object = K_MK_NULL;

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_scheduler_wake ( void )
{
   /* This function run from the PendSV interrupt handler. It may be preempted by a system call executed */
   /* from an interrupt vector. Mask interrupts to prevent preemption inside the */
   /* critical section */

   T_mkList* l_blockedList = K_MK_NULL;
   T_mkTask* l_currentTask;

   /* Enter the critical section */
   uint32_t l_mask = _mk_scheduler_mask ( K_MK_SCHEDULER_SVC_PRIORITY );

   /* Retrieve the first task in the delayed task list */
   l_currentTask = g_mkScheduler.delayList.current;

   /* Remove expired tasks from the delayed task list */
   while ( ( l_currentTask != K_MK_NULL ) && ( l_currentTask->tick.timeout == g_mkScheduler.tickRegister ) )
   {
      /* Remove the current task from the delayed task list */
      mk_list_remove ( &g_mkScheduler.delayList, l_currentTask, K_MK_LIST_TASK );

      /* Check if the task has the blocked attribute */
      if ( ( l_currentTask->attribute.state & K_MK_STATE_BLOCKED ) == K_MK_STATE_BLOCKED )
      {
         /* Retrieve the address of the blocked list */
         l_blockedList = ( T_mkList* ) ( ( T_mkAddr* ) l_currentTask->synchro.object + 3 );
         /* Remove the current task from the blocked task list */
         mk_list_remove ( l_blockedList, l_currentTask, K_MK_LIST_SYNC );
         /* Start the priority disinheritance process */
         /* The task "object" pointer references the synchronization object that caused the block. */
         mk_call_disinherit ( l_blockedList, l_currentTask );
         /* Reset the synchronization object */
         mk_wake_clearSynchronisation ( l_currentTask, l_currentTask->synchro.object );
      }

      else
      {
         /* Do nothing */
      }

      /* Add the current task to the ready task list */
      mk_list_add ( &g_mkScheduler.readyList [ l_currentTask->attribute.currentPriority ], l_currentTask );

      /* Reset the timing attributes */
      l_currentTask->tick.count = 0;
      l_currentTask->tick.timeout = 0;

      /* Update the task state */
      /* K_MK_STATE_SUSPENDED can occur when sending a message to a mailbox. */
      /* When the timeout expires, the send failed. */
      /* Do not set the task state to suspended */
      l_currentTask->attribute.state = K_MK_STATE_READY;

      /* Update the priority level */
      mk_call_increasePriority ( l_currentTask->attribute.currentPriority );

      /* Move to the next task */
      l_currentTask = g_mkScheduler.delayList.current;
   }

   /* Exit the critical section */
   _mk_scheduler_unmask ( l_mask );

   return;
}