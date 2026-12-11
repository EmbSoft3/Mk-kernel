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
* @file mk_call_synchronise.c
* @brief Definition of the mk_call_synchronise function.
* @date June 30, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief Switch the synchronization object of a message box to its antagonist object.
 * @details Once a post (or a pend) has succeeded, the tasks blocked on the antagonist object
 *          (the pender for a post, the poster for a pend) may be unblocked. This function makes
 *          the antagonist object and its function the ones to synchronize, and clears the release
 *          function so that mk_call_unblock only synchronizes the waiting task and does not
 *          release anything a second time.
 * @endinternal
 */

static void mk_call_swap ( T_mkSVCObject* p_mkObject )
{
   /* Switch the synchronization object: the antagonist object and its function become the ones to synchronize */
   p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ] = p_mkObject->data [ K_MK_OFFSET_UNSYNC_HANDLE ];
   p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] = p_mkObject->data [ K_MK_OFFSET_UNSYNC_FUNCTION ];

   /* Clear the release function: there is nothing to release, only the waiting task has to be synchronized */
   p_mkObject->data [ K_MK_OFFSET_UNSYNC_FUNCTION ] = K_MK_NULL;

   return;
}

/**
 * @internal
 * @brief Designate the current task as the task to suspend.
 * @details The suspension routine operates on the task referenced by the K_MK_OFFSET_TASK_HANDLE
 *          field. This function makes it point to the task which executed the system call.
 * @endinternal
 */

static void mk_call_swapTask ( T_mkSVCObject* p_mkObject )
{
   /* Swap the task instances: the task to suspend is the current task */
   p_mkObject->data [ K_MK_OFFSET_TASK_HANDLE ] = p_mkObject->data [ K_MK_OFFSET_TASK_CURRENT ];

   return;
}

/**
 * @internal
 * @brief Execute the generic synchronization sequence.
 * @details This sequence is shared by all the synchronization objects. It is executed once the
 *          mk_call_handleXXX function of the object has validated the parameters and has filled
 *          the SVC object with the synchronization functions and instances. It performs the
 *          following operations:
 *          \li Check the rights of the task which executed the system call.
 *          \li Execute the synchronization function of the object.
 *          \li If the object is obtained (K_MK_SYNC_OK), wake up the task waiting on the antagonist
 *              object (message boxes only) and suspend the current task if required.
 *          \li If the object is not available (K_MK_SYNC_KO), block the task when a timeout is
 *              configured (mk_call_block), otherwise return immediately.
 * @endinternal
 */

static T_mkCode mk_call_executeSynchronise ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkCode l_result = K_MK_OK;
   uint32_t l_type, l_sync, l_state, l_localResult;

   /* Retrieve the list of tasks blocked on the antagonist object */
   /* The list of blocked tasks is always located at word 3 of a synchronization object */
   T_mkList* l_list = ( T_mkList* ) ( ( T_mkAddr* ) p_mkObject->data [ K_MK_OFFSET_UNSYNC_HANDLE ] + 3 );

   /* Retrieve the synchronization function of the object */
   T_mkSyncFunction l_synchronize = _mk_call_addrToSync ( p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] );

   /* Retrieve the type of the synchronization object */
   l_type = mk_call_type ( p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ] );

   /* Analyze the rights of the task which executed the system call */
   l_localResult = mk_call_isProtectedObject ( l_type, p_mkStatus );

   /* If the system call can be executed */
   if ( l_localResult == K_MK_AREA_UNPROTECTED )
   {
      /* Clear the protection bit of the object type */
      l_type = l_type & ( uint32_t ) ( ~K_MK_AREA_PROTECTED );

      /* Execute the synchronization function of the object */
      l_sync = l_synchronize ( p_mkObject->data [ K_MK_OFFSET_TASK_CURRENT ], p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ],
                               p_mkObject->data [ K_MK_OFFSET_PARAM_OBJECT ], p_mkObject->data [ K_MK_OFFSET_MESSAGE ], p_mkStatus );

      /* If the synchronization object has not been obtained */
      if ( l_sync == K_MK_SYNC_KO )
      {
         /* If the timeout value is not null, the task must be blocked */
         if ( p_mkObject->data [ K_MK_OFFSET_TICK ] != 0 )
         {
            /* Insert the current task in the list of blocked tasks of the object */
            mk_call_block ( p_mkObject, l_type, p_mkStatus );
         }

         else
         {
            /* If the system call was executed from an interrupt vector */
            if ( p_mkStatus != K_MK_ISR_NO )
            {
               /* An interrupt vector cannot wait for an object. This case should have been filtered out */
               /* upstream by the mk_call_handleXXX functions: trigger the error handler */
               mk_handler_kernelFault ( K_MK_ERROR_SYNC1, p_mkObject, p_mkStatus );
            }

            else
            {
               /* Do nothing */
               /* The task is not blocked: the API function detects the failure with the synchro.object field (K_MK_NULL) */
            }
         }
      }

      /* Otherwise if the synchronization object has been obtained */
      else if ( l_sync == K_MK_SYNC_OK )
      {
         /* If the synchronization object is a message box */
         if ( l_type == K_MK_ID_MAIL )
         {
            /* Retrieve the next state of the task */
            l_state = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_NEXT_STATE ];

            /* If at least one task is waiting on the antagonist object */
            if ( l_list->current != K_MK_NULL )
            {
               /* Switch to the antagonist object */
               mk_call_swap ( p_mkObject );

               /* Wake up the task waiting on the antagonist object */
               /* The antagonist function is applied to this task (mk_mail_get after a post, mk_mail_set after a pend) */
               mk_call_unblock ( p_mkObject, p_mkStatus );
            }

            else
            {
               /* Do nothing */
            }

            /* If the task must be suspended after the message transfer */
            if ( l_state == K_MK_STATE_SUSPENDED )
            {
               /* If the system call was executed from an interrupt vector */
               if ( p_mkStatus != K_MK_ISR_NO )
               {
                  /* An interrupt vector cannot be suspended. This case should have been filtered out */
                  /* upstream: trigger the error handler */
                  mk_handler_kernelFault ( K_MK_ERROR_SYNC4, p_mkObject, p_mkStatus );
               }

               else
               {
                  /* Designate the current task as the task to suspend */
                  mk_call_swapTask ( p_mkObject );

                  /* Suspend the task */
                  mk_call_suspend ( p_mkObject, p_mkStatus );
               }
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

      /* Else if the synchronization object has not been obtained because of insufficient permissions */
      /* K_MK_SYNC_RIGHT is a code dedicated to message boxes */
      else if ( l_sync == K_MK_SYNC_RIGHT )
      {
         l_result = K_MK_ERROR_RIGHT;
      }

      /* Else if the synchronization object has not been obtained because of an invalid parameter */
      /* K_MK_SYNC_PARAM is a code dedicated to pools (corruption of the pool) */
      else if ( l_sync == K_MK_SYNC_PARAM )
      {
         l_result = K_MK_ERROR_PARAM;
      }

      else
      {
         /* Do nothing */
      }
   }

   else
   {
      /* The task does not have sufficient rights to use this object */
      l_result = K_MK_ERROR_RIGHT;
   }

   return ( l_result );
}

/**
 * @internal
 * @brief Analyze and configure the system calls dedicated to message boxes (mk_mail_post and mk_mail_pend).
 * @details A message box contains two antagonist synchronization objects, each with its own list of
 *          blocked tasks: the poster (a post waits for a free slot) and the pender (a pend waits for a
 *          message). This function selects the object to synchronize (the one the calling task needs)
 *          and its antagonist (the one whose waiting tasks may be unblocked by the operation) according
 *          to the system call, then launches the generic synchronization sequence.
 * @endinternal
 */

static T_mkCode mk_call_handleMail ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkCode l_result;

   /* Retrieve the message box instance */
   /* Unlike the other objects, it is provided through K_MK_OFFSET_PARAM_OBJECT. The K_MK_OFFSET_SYNC_HANDLE */
   /* field is configured below with the poster or the pender of the message box */
   T_mkMail* l_mail = ( T_mkMail* ) p_mkObject->data [ K_MK_OFFSET_PARAM_OBJECT ];

   /* Check the validity of the address */
   l_result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkMailPool.mail [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_MAILS,
                                      sizeof ( T_mkMail ), ( T_mkAddr ) l_mail );

   /* If the message box is valid (correct address and message box not deleted) */
   if ( ( l_result == K_MK_OK ) && ( l_mail->createByAddr != K_MK_INVALID_HANDLE ) )
   {
      /* If the system call was executed by the mk_mail_post function */
      if ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_MAILBOX_POST_FUNCTION )
      {
         /* If a free slot is available in the message box or if this function is not executed from an interrupt vector */
         /* (a task can wait for a free slot, an interrupt vector cannot) */
         if ( ( l_mail->unused.item != K_MK_NULL ) || ( p_mkStatus == K_MK_ISR_NO ) )
         {
            /* Configure the synchronization functions */
            /* The message is written (mk_mail_set) and the waiting task, if any, reads it (mk_mail_get) */
            p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_mailToAddr ( mk_mail_set );
            p_mkObject->data [ K_MK_OFFSET_UNSYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_mailToAddr ( mk_mail_get );

            /* Configure the instance pointers: the poster is synchronized, the pender is its antagonist */
            p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ] = ( T_mkAddr ) ( &l_mail->poster );
            p_mkObject->data [ K_MK_OFFSET_UNSYNC_HANDLE ] = ( T_mkAddr ) ( &l_mail->pender );

            /* Execute the synchronization sequence */
            l_result = mk_call_executeSynchronise ( p_mkObject, p_mkStatus );
         }

         else
         {
            /* No free slot and the caller is an interrupt vector: waiting is impossible, the call times out immediately */
            l_result = K_MK_ERROR_TIMEOUT;
         }
      }

      /* Otherwise if the system call was executed by the mk_mail_pend function */
      else if ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_MAILBOX_PEND_FUNCTION )
      {
         /* If a message is available in the message box or if this function is not executed from an interrupt vector */
         /* (a task can wait for a message, an interrupt vector cannot) */
         if ( ( l_mail->pender.item != K_MK_NULL ) || ( p_mkStatus == K_MK_ISR_NO ) )
         {
            /* Configure the synchronization functions */
            /* The message is read (mk_mail_get) and the waiting task, if any, writes its message (mk_mail_set) */
            p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_mailToAddr ( mk_mail_get );
            p_mkObject->data [ K_MK_OFFSET_UNSYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_mailToAddr ( mk_mail_set );

            /* Configure the instance pointers: the pender is synchronized, the poster is its antagonist */
            p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ] = ( T_mkAddr ) ( &l_mail->pender );
            p_mkObject->data [ K_MK_OFFSET_UNSYNC_HANDLE ] = ( T_mkAddr ) ( &l_mail->poster );

            /* Execute the synchronization sequence */
            l_result = mk_call_executeSynchronise ( p_mkObject, p_mkStatus );
         }

         else
         {
            /* No message available and the caller is an interrupt vector: waiting is impossible, the call times out immediately */
            l_result = K_MK_ERROR_TIMEOUT;
         }
      }

      else
      {
         /* Do nothing */
      }
   }

   else
   {
      /* Invalid message box address or message box already deleted */
      l_result = K_MK_ERROR_PARAM;
   }

   return ( l_result );
}

/**
 * @internal
 * @brief Analyze and configure the system calls dedicated to event fields (mk_event_wait and mk_event_clear).
 * @details This function checks the event field and its parameters, selects the synchronization function
 *          (mk_event_modify to wait for events, mk_event_raz to clear them) then launches the generic
 *          synchronization sequence.
 * @endinternal
 */

static T_mkCode mk_call_handleEvent ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkCode l_result;

   /* Retrieve the event field instance */
   T_mkEvent* l_event = ( T_mkEvent* ) p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ];

   /* Retrieve the flags (events and options) passed to the system call */
   uint32_t l_flag = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_PARAM_OBJECT ]; 

   uint32_t l_type = 0;

   /* Check the validity of the address */
   l_result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkEventPool.event [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_EVENTS,
                                      sizeof ( T_mkEvent ), ( T_mkAddr ) l_event );

   /* If the event field is valid and if the wait / reset flag is not null (immediate return with AND or infinite wait with OR) */
   if ( ( l_result == K_MK_OK ) && ( l_event->createByAddr != K_MK_INVALID_HANDLE ) && 
      ( ( l_flag & ( ~K_MK_EVENT_MASK ) ) != 0 ) )
   {
      /* If the system call was executed by the mk_event_wait function */
      if ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_EVENT_WAIT_FUNCTION )
      {
         /* Retrieve the type of the event field without the protection bit */
         l_type =  l_event->type & ( uint32_t ) ( ~K_MK_AREA_PROTECTED );
         
         /* If the event field is of flag type (a single task can wait) and if a task is already waiting for the event */
         if ( ( l_type == K_MK_ID_EVENT_SINGLE ) && ( l_event->pendingList.current != K_MK_NULL ) )
         {
            /* A second task cannot wait on this event field */
            l_result = K_MK_ERROR_NOT_AVAILABLE;
         }

         else
         {
            /* Configure the synchronization function */
            p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_eventToAddr ( mk_event_modify );

            /* Execute the synchronization sequence */
            l_result = mk_call_executeSynchronise ( p_mkObject, p_mkStatus );
         }
      }

      /* Otherwise if the system call was executed by the mk_event_clear function */
      else if ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_EVENT_CLEAR_FUNCTION )
      {
         /* Configure the synchronization function */
         p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_eventToAddr ( mk_event_raz );

         /* Configure the reset mask (the bits covered by K_MK_EVENT_MASK are removed) */
         p_mkObject->data [ K_MK_OFFSET_PARAM_OBJECT ] = ( T_mkAddr ) ( ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_PARAM_OBJECT ] & ( ~K_MK_EVENT_MASK ) ) ;

         /* Execute the synchronization sequence */
         l_result =mk_call_executeSynchronise ( p_mkObject, p_mkStatus );
      }

      else
      {
         /* Do nothing */
      }
   }

   else
   {
      /* Invalid event field, event field already deleted or no event selected */
      l_result = K_MK_ERROR_PARAM;
   }

   return ( l_result );
}

/**
 * @internal
 * @brief Analyze and configure the system call dedicated to pools (mk_pool_allocSafe).
 * @details This function checks the pool, selects the synchronization function (mk_pool_take) and
 *          provides the location where the address of the allocated block will be stored, then
 *          launches the generic synchronization sequence. When a task is blocked on an empty pool,
 *          the same function is applied to it later, when a block is released.
 * @endinternal
 */

static T_mkCode mk_call_handlePool ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkCode l_result;

   /* Retrieve the pool instance */
   T_mkPool* l_pool = ( T_mkPool* ) p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ];

   /* Check the validity of the address */
   l_result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkAreaPool.poolArea [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_POOLS,
                                      sizeof ( T_mkPool ), p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ] );

   /* If the instance is valid */
   if ( ( l_result == K_MK_OK ) && ( l_pool->createByAddr != K_MK_INVALID_HANDLE ) )
   {
      /* If the system call was executed by the mk_pool_allocSafe function */
      if ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_POOL_ALLOC_FUNCTION )
      {
         /* Configure the synchronization function */
         p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_poolTakeToAddr ( mk_pool_take );

         /* Configure the message parameter with the address of the handle field of the SVC object */
         /* The synchronization function stores the address of the allocated block in it */
         p_mkObject->data [ K_MK_OFFSET_MESSAGE ] = ( T_mkAddr* ) ( &p_mkObject->handle );

         /* Execute the synchronization sequence */
         l_result = mk_call_executeSynchronise ( p_mkObject, p_mkStatus );
      }

      else
      {
         /* Do nothing */
      }
   }

   else
   {
      /* Invalid pool address or pool already deleted */
      l_result = K_MK_ERROR_PARAM;
   }

   return ( l_result );
}

/**
 * @internal
 * @brief Analyze and configure the system call dedicated to mutexes (mk_mutex_take).
 * @details This function checks the mutex, rejects nested takes (a task can own only one mutex at a time),
 *          selects the synchronization function (mk_mutex_lock) then launches the generic synchronization
 *          sequence. The priority inheritance is performed by mk_call_block when the task has to wait.
 * @endinternal
 */

static T_mkCode mk_call_handleMutex ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkCode l_result;

   /* Retrieve the mutex instance */
   T_mkMutex* l_mutex = ( T_mkMutex* ) p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ];

   /* Check the validity of the address */
   l_result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkMutexPool.mutex [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_MUTEX,
                                      sizeof ( T_mkMutex ), p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ] );

   /* If the mutex is valid */
   if ( ( l_result == K_MK_OK ) && ( l_mutex->createByAddr != K_MK_INVALID_HANDLE ) )
   {
      /* If the system call was executed by the mk_mutex_take function */
      if ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_MUTEX_TAKE_FUNCTION )
      {
         /* If the current task does not already own a mutex */
         if ( g_mkScheduler.currentTask->synchro.mutex == K_MK_NULL )
         {
            /* Configure the synchronization function */
            p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_mutexToAddr ( mk_mutex_lock );

            /* Execute the synchronization sequence */
            l_result = mk_call_executeSynchronise ( p_mkObject, p_mkStatus );
         }

         else
         {
            /* The task already owns a mutex: nested takes are forbidden */
            l_result = K_MK_ERROR_NESTED;
         }
      }

      else
      {
         /* Do nothing */
      }
   }

   else
   {
      /* Invalid mutex address or mutex already deleted */
      l_result = K_MK_ERROR_PARAM;
   }

   return ( l_result );
}

/**
 * @internal
 * @brief Analyze and configure the system call dedicated to semaphores (mk_semaphore_take).
 * @details This function checks the semaphore, selects the synchronization function (mk_semaphore_lock)
 *          then launches the generic synchronization sequence.
 * @endinternal
 */

static T_mkCode mk_call_handleSemaphore ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkCode l_result;

   /* Retrieve the semaphore instance */
   T_mkSemaphore* l_semaphore = ( T_mkSemaphore* ) p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ];

   /* Check the validity of the address */
   l_result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkSemaphorePool.semaphore [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_SEMAPHORES,
                                      sizeof ( T_mkSemaphore ), p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ] );

   /* If the semaphore is valid */
   if ( ( l_result == K_MK_OK ) && ( l_semaphore->createByAddr != K_MK_INVALID_HANDLE ) )
   {
      /* If the system call was executed by the mk_semaphore_take function */
      if ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_SEMAPHORE_TAKE_FUNCTION )
      {
         /* Configure the synchronization function */
         p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_semaphoreToAddr ( mk_semaphore_lock );

         /* Execute the synchronization sequence */
         l_result = mk_call_executeSynchronise ( p_mkObject, p_mkStatus );
      }

      else
      {
         /* Do nothing */
      }
   }

   else
   {
      /* Invalid semaphore address or semaphore already deleted */
      l_result = K_MK_ERROR_PARAM;
   }

   return ( l_result );
}

/**
 * @internal
 * @brief Process the system calls which try to obtain a synchronization object.
 * @details This function is the entry point of the synchronization family of system calls (event wait / clear,
 *          message box post / pend, pool allocation, mutex take and semaphore take). It performs the following
 *          operations:
 *          \li Compute the deadline of the timeout when a wait is requested.
 *          \li Select the mk_call_handleXXX function matching the object type. This function checks the object
 *              and fills the SVC object with the synchronization functions and instances.
 *          \li The generic sequence (mk_call_executeSynchronise) then tries to obtain the object and blocks
 *              the task if the object is not available and if a timeout is configured.
 *          The outcome is returned to the API function through the result field of the SVC object and the
 *          synchro.object field of the task (see the synchronization article of the documentation).
 * @endinternal
 */

void mk_call_synchronise ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   /* Initialize the result of the system call */
   p_mkObject->result = K_MK_OK;

   /* If a timeout must be configured */
   if ( p_mkObject->data [ K_MK_OFFSET_TICK ] != 0 )
   {
      /* Compute the deadline of the timeout from the current value of the tick register */
      p_mkObject->data [ K_MK_OFFSET_TIMEOUT ] = ( T_mkAddr )
            ( g_mkScheduler.tickRegister + ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_TICK ] );
   }

   else
   {
      /* Do nothing */
   }

   /* If the system call was executed by the mk_event_wait or mk_event_clear functions */
   if ( ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_EVENT_WAIT_FUNCTION ) || ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_EVENT_CLEAR_FUNCTION ) )
   {
      /* Analyze and configure the attributes of the system call */
      p_mkObject->result = mk_call_handleEvent ( p_mkObject, p_mkStatus );
   }

   /* Otherwise if the system call was executed by the mk_mail_post or mk_mail_pend functions */
   else if ( ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_MAILBOX_POST_FUNCTION ) || ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_MAILBOX_PEND_FUNCTION ) )
   {
      /* Analyze and configure the attributes of the system call */
      p_mkObject->result = mk_call_handleMail ( p_mkObject, p_mkStatus );
   }

   /* Otherwise if the system call was executed by the mk_pool_allocSafe function */
   else if ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_POOL_ALLOC_FUNCTION )
   {
      /* Analyze and configure the attributes of the system call */
      p_mkObject->result = mk_call_handlePool ( p_mkObject, p_mkStatus );
   }

   /* Otherwise if the system call was executed by the mk_mutex_take function */
   else if ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_MUTEX_TAKE_FUNCTION )
   {
      /* Analyze and configure the attributes of the system call */
      p_mkObject->result = mk_call_handleMutex ( p_mkObject, p_mkStatus );
   }

   /* Otherwise if the system call was executed by the mk_semaphore_take function */
   else if ( p_mkObject->type == K_MK_SYSCALL_SYNCHRO_SEMAPHORE_TAKE_FUNCTION )
   {
      /* Analyze and configure the attributes of the system call */
      p_mkObject->result = mk_call_handleSemaphore ( p_mkObject, p_mkStatus );
   }

   else
   {
      /* Do nothing */
   }

   return;
}