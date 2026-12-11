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
* @file mk_call_terminate.c
* @brief Definition of the mk_call_terminate function.
* @date July 8, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkCode mk_call_free ( T_mkTask* p_mkTask )
{
   T_mkCode l_result = K_MK_OK, l_return = K_MK_OK;

   /* If the stack has been dynamically allocated */
   if ( p_mkTask->pool != K_MK_NULL )
   {
      /* Free the stack */
      l_return = mk_pool_free ( p_mkTask->pool, p_mkTask->stack.end );
   }

   else
   {
      /* Do nothing */
   }

   /* Free the task */
   l_result = mk_pool_free ( &g_mkTaskPool.pool, ( T_mkAddr ) p_mkTask );

   /* If an error occurred */
   if ( l_return != K_MK_OK )
   {
      l_result = K_MK_ERROR_MALLOC;
   }

   else
   {
      /* Do nothing */
   }

   return ( l_result );
}

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_call_unblockMutex ( T_mkMutex* p_mkMutex, T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   uint32_t l_syncResult;

   /* Release the synchronization object */
   l_syncResult = mk_mutex_unlock ( K_MK_NULL, p_mkMutex, K_MK_NULL, K_MK_NULL, 0 );

   /* If no error occurred */
   if ( l_syncResult == K_MK_SYNC_OK )
   {
      /* If a task is waiting for the mutex */
      if ( p_mkMutex->pendingList.current != K_MK_NULL )
      {
         /* Synchronize the mutex */
         l_syncResult = mk_mutex_lock ( p_mkMutex->pendingList.current, p_mkMutex, K_MK_NULL, K_MK_NULL, 0 );

         /* If the blocked task is synchronized */
         if ( l_syncResult == K_MK_SYNC_OK )
         {
            /* Wake up the blocked task */
            mk_call_wakeTask ( &p_mkMutex->pendingList, p_mkMutex->pendingList.current, p_mkStatus );
         }

         else
         {
            /* Do nothing */
         }
      }

      else
      {
         /* Do nothing */
      }
   }

   else
   {
      /* Execute the error handler */
      mk_handler_kernelFault ( K_MK_ERROR_SYNC2, p_mkObject, p_mkStatus );
   }

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkCode mk_call_remove ( T_mkTask* p_mkTask, T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkCode l_result;
   T_mkList* l_list = K_MK_NULL;
   T_mkMutex* l_mutex = ( T_mkMutex* ) p_mkTask->synchro.mutex;

   /* If the task to be deleted is the owner of a mutex */
   if ( ( l_mutex != K_MK_NULL ) && ( p_mkTask == l_mutex->owner ) )
   {
      /* The task cannot own more than one mutex at a time (no nesting). */
      /* It is not necessary to manage the priority inheritance mechanism because the task that owns the mutex */
      /* inherits the priority of the tasks waiting for the object. */
      /* The purpose of this function is to delete this task. */

      /* However, the next task waiting for the object must be unblocked */
      mk_call_unblockMutex ( l_mutex, p_mkObject, p_mkStatus );
   }

   else
   {
      /* Do nothing */
   }

   /* If the task is blocked */
   if ( ( p_mkTask->attribute.state & K_MK_STATE_BLOCKED ) == K_MK_STATE_BLOCKED )
   {
      /* A task can become blocked following the system calls below: */
      /* Type T_mkEvent : mk_event_wait (mk_event_modify) */
      /* Type T_mkMutex : mk_mutex_take (mk_mutex_lock) */
      /* Type T_mkSemaphore : mk_semaphore_take (mk_semaphore_lock) */
      /* Type T_mkPool : mk_pool_allocSafe (mk_pool_take) */
      /* Type T_mkMail : mk_mail_post (mk_mail_set), mk_mail_pend (mk_mail_get) */

      /* If the task is blocked, there is no special action to perform. */
      /* It is only necessary to remove the task from the list of blocked tasks. */
      /* During blocking, the 'object' parameter is updated with the address of the synchronization object by the */
      /* mk_call_block function. */

      /* Retrieve the address of the list of blocked tasks */
      l_list = ( T_mkList* ) ( ( T_mkAddr* ) p_mkTask->synchro.object + 3 );

      /* Remove the task from the list of blocked tasks */
      mk_list_remove ( l_list, p_mkTask, K_MK_LIST_SYNC );
   }

   else
   {
      /* Do nothing */
   }

   /* If the task is delayed */
   if ( ( p_mkTask->attribute.state & K_MK_STATE_DELAYED ) == K_MK_STATE_DELAYED )
   {
      /* Remove the task from the list of delayed tasks */
      mk_list_remove ( &g_mkScheduler.delayList, p_mkTask, K_MK_LIST_TASK );
   }

   else
   {
      /* Do nothing */
   }

   /* For T_mkMail and T_mkEvent objects, there is no special action to perform. */
   /* For T_mkPool and T_mkSemaphore objects, the reserved tokens or memory blocks allocated by the task */
   /* to be deleted are lost and cannot be recovered. */

   /* If the task is in the list of tasks ready to be executed */
   if ( p_mkTask->attribute.state == K_MK_STATE_READY )
   {
      /* Remove the task from the list of tasks ready to be executed */
      mk_list_remove ( &g_mkScheduler.readyList [ p_mkTask->attribute.currentPriority ], p_mkTask, K_MK_LIST_TASK );

      /* Update the current priority level */
      mk_call_decreasePriority ( &g_mkScheduler.readyList [ p_mkTask->attribute.currentPriority ], p_mkTask->attribute.currentPriority );
   }

   /* Else if the task is in the suspended state */
   else if ( p_mkTask->attribute.state == K_MK_STATE_SUSPENDED )
   {
      /* Remove the task from the list of suspended tasks */
      mk_list_remove ( &g_mkScheduler.suspendList, p_mkTask, K_MK_LIST_TASK );
   }

   else
   {
      /* Do nothing */
   }

   /* Update the state of the task */
   p_mkTask->attribute.state = K_MK_STATE_DELETED;

   /* Deallocate the dynamic memory */
   l_result = mk_call_free ( p_mkTask );

   return ( l_result );
}

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_call_executeTerminate ( T_mkSVCObject* p_mkObject, T_mkTask* p_mkTask, uint32_t p_mkStatus )
{
   T_mkCode l_result;

   /* Delete the task */
   l_result = mk_call_remove ( p_mkTask, p_mkObject, p_mkStatus );

   /* If the deletion failed */
   if ( l_result != K_MK_OK )
   {
      /* Execute the error handler */
      mk_handler_kernelFault ( K_MK_ERROR_TERMINATE, p_mkObject, p_mkStatus );
   }

   else
   {
      /* Decrement the number of alive tasks */
      g_mkScheduler.taskCounter--;

      /* If a context switch must be performed */
      if ( p_mkTask == g_mkScheduler.currentTask )
      {
         /* Trigger a context switch */
         mk_scheduler_pend ( p_mkStatus );
      }

      else
      {
         /* Do nothing */
      }
   }

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_terminate ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkTask* l_task = ( T_mkTask* ) p_mkObject->data [ K_MK_OFFSET_TASK_HANDLE ];

   /* Check the validity of the address */
   p_mkObject->result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkTaskPool.task [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_TASKS,
                                                sizeof ( T_mkTask ), ( T_mkAddr ) l_task );

   /* If the task is valid */
   if ( ( p_mkObject->result == K_MK_OK ) && ( l_task->attribute.state != K_MK_STATE_DELETED ) )
   {
      /* Analyze the rights of the task that executed the system call */
      uint32_t l_right = mk_call_isProtectedTask ( l_task, p_mkStatus );

      /* If the system call can be executed */
      if ( l_right == K_MK_AREA_UNPROTECTED )
      {
         /* Execute the task deletion sequence */
         mk_call_executeTerminate ( p_mkObject, l_task, p_mkStatus );
      }

      else
      {
         /* Do nothing */
      }
   }

   else
   {
      p_mkObject->result = K_MK_ERROR_PARAM;
   }

   return;
}