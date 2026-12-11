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
* @file mk_call_unblock.c
* @brief Definition of the mk_call_unblock function.
* @date June 30, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief Designate the task owning an SVC object as the task to suspend.
 * @details The suspension routine operates on the task referenced by the K_MK_OFFSET_TASK_HANDLE field.
 *          The SVC object received here belongs to a blocked task: this function makes the task handle
 *          point to that task and returns the object so that it can be passed to mk_call_suspend.
 * @endinternal
 */

static T_mkSVCObject* mk_call_swapObj ( T_mkSVCObject* p_mkObject )
{
   /* Swap the task instances: the task to suspend is the task owning the SVC object */
   p_mkObject->data [ K_MK_OFFSET_TASK_HANDLE ] = p_mkObject->data [ K_MK_OFFSET_TASK_CURRENT ];

   return ( p_mkObject );
}

/**
 * @internal
 * @brief Restore the base priority of a task after a priority inheritance.
 * @details A task which owns a mutex may have inherited the priority of a higher priority task blocked on this
 *          mutex. When the mutex is released, the task must retrieve its base priority. This function does
 *          nothing for the other types of synchronization objects.
 * @endinternal
 */

static void mk_call_disinheritTask ( T_mkSVCObject* p_mkObject, T_mkTask* p_mkTask )
{
   /* Retrieve the type of the synchronization object without the protection bit */
   uint32_t l_type = mk_call_type ( p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ] ) & ( uint32_t ) ( ~K_MK_AREA_PROTECTED );

   /* If a priority disinheritance must be performed (mutex only) */
   /* The current priority differs from the base priority only if the task has inherited a priority */
   if ( ( l_type == K_MK_ID_MUTEX ) && ( p_mkTask->attribute.currentPriority != p_mkTask->attribute.priority ) )
   {
      /* Move the task from the ready list of its inherited priority to the ready list of its base priority */
      mk_call_swapToReadyList ( p_mkTask, p_mkTask->attribute.currentPriority, p_mkTask->attribute.priority );

      /* The current task retrieves its base priority */
      p_mkTask->attribute.currentPriority = p_mkTask->attribute.priority;
   }

   else
   {
      /* Do nothing */
   }

   return;
}

/**
 * @internal
 * @brief Execute the release function of a synchronization object.
 * @details The release function makes the object available again (unlock a mutex, give back a token,
 *          release a pool block, set the event flags, free a slot...). It is optional: when no release
 *          function is configured (K_MK_NULL), there is nothing to release and K_MK_SYNC_OK is returned.
 *          This is the case for message boxes, which have already been handled by mk_call_synchronise.
 * @return One of the K_MK_SYNC_xxx codes returned by the release function.
 * @endinternal
 */

static uint32_t mk_call_unsynchroniseTask ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   uint32_t l_result = K_MK_SYNC_OK;

   /* Retrieve the address of the release function of the synchronization object */
   T_mkSyncFunction l_synchronize = _mk_call_addrToSync ( p_mkObject->data [ K_MK_OFFSET_UNSYNC_FUNCTION ] );

   /* If the release function must be executed */
   if ( l_synchronize != K_MK_NULL )
   {
      /* Execute the release function */
      /* The task parameter is null because the function is not applied to a task */
      l_result = l_synchronize ( K_MK_NULL, p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ], p_mkObject->data [ K_MK_OFFSET_PARAM_OBJECT ], p_mkObject->data [ K_MK_OFFSET_MESSAGE ], p_mkStatus );
   }

   else
   {
      /* Do nothing */
   }

   return ( l_result );
}

/**
 * @internal
 * @brief Execute the synchronization function of an object on a blocked task.
 * @details The synchronization function is the one which is used by the task to obtain the object
 *          (mk_mutex_lock, mk_semaphore_lock, mk_pool_take...). It is applied here on behalf of a task blocked
 *          on the object. The message of the task (synchro.message) is passed to the function so that it can
 *          complete the operation of the task, for example by copying a message for a message box or by storing
 *          the address of the allocated block for a pool.
 * @return One of the K_MK_SYNC_xxx codes returned by the synchronization function.
 * @endinternal
 */

static uint32_t mk_call_synchroniseTask ( T_mkSVCObject* p_mkObject, T_mkTask* p_mkTask, uint32_t p_mkStatus )
{
   /* Retrieve the address of the synchronization function */
   T_mkSyncFunction l_synchronize = _mk_call_addrToSync ( p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] );

   /* Execute the synchronization function on the blocked task */
   uint32_t l_result = l_synchronize ( ( T_mkAddr ) p_mkTask, p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ], p_mkObject->data [ K_MK_OFFSET_PARAM_OBJECT ], p_mkTask->synchro.message, p_mkStatus );

   return ( l_result );
}

/**
 * @internal
 * @brief Execute the generic unblock sequence.
 * @details This sequence is shared by all the synchronization objects. It is executed once the
 *          mk_call_handleXXX function of the object has validated the parameters and has filled
 *          the SVC object with the release and synchronization functions. It performs the
 *          following operations:
 *          \li Check the rights of the task which executed the system call.
 *          \li Execute the release function so that the object becomes available again.
 *          \li Restore the base priority of the current task after a priority inheritance (mutex only).
 *          \li Examine the tasks blocked on the object, from the highest priority one, and execute the
 *              synchronization function on each of them. A task for which the function returns K_MK_SYNC_OK
 *              obtains the object and is woken up (or suspended if it has just sent a message).
 *              A task for which the function returns K_MK_SYNC_INHIB stays blocked.
 *          \li Stop after the first synchronized task, except for the object types whose status bit
 *              (bit 0 of the type) is set, for which the whole list is traversed (event fields with
 *              several waiting tasks).
 * @endinternal
 */

static T_mkCode mk_call_executeUnblock ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkCode l_result = K_MK_OK;
   
   /* Retrieve the address of the list of blocked tasks */
   /* The list of blocked tasks is always located at word 3 of a synchronization object */
   T_mkList* l_blockedList = ( T_mkList* ) ( ( T_mkAddr* ) p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ] + 3 );

   /* Retrieve the address of the highest priority task */
   T_mkTask* l_task = l_blockedList->current;

   /* Initialize a work pointer on the first task of the list */
   /* It is used to detect the end of the traversal of the list */
   T_mkTask* l_firstTask = l_blockedList->current;

   /* Retrieve the address of the current task */
   T_mkTask* l_currentTask = ( T_mkTask* ) p_mkObject->data [ K_MK_OFFSET_TASK_CURRENT ];

   /* Retrieve the type of the synchronization object */
   uint32_t l_type = mk_call_type ( p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ] );

   /* Analyze the rights of the task which executed the system call */
   uint32_t l_localResult = mk_call_isProtectedObject ( l_type, p_mkStatus );

   /* If the system call can be executed */
   if ( l_localResult == K_MK_AREA_UNPROTECTED )
   {
      /* Keep only the status bit of the object type */
      /* When it is set, all the blocked tasks must be examined (see the loop condition below) */
      l_type = l_type & K_MK_ID_MASK;

      /* Release the synchronization object held by the task which executed the system call */
      l_localResult = mk_call_unsynchroniseTask ( p_mkObject, p_mkStatus );

      /* If the synchronization object is available */
      if ( l_localResult == K_MK_SYNC_OK )
      {
         /* Disinherit the priority (mutex only) */
         mk_call_disinheritTask ( p_mkObject, l_currentTask );

         /* If at least one task is waiting for the synchronization object */
         if ( l_task != K_MK_NULL )
         {
            do /* Execute at least once */
            {
               /* If the head of the blocked list has changed (the former first task has been removed from the list) */
               if ( l_firstTask != l_blockedList->current )
               {
                  /* Update the pointer to the first task of the list */
                  l_firstTask = l_blockedList->current;
               }

               else
               {
                  /* Do nothing */
               }

               /* Save the address of the next task in the list of blocked tasks */
               /* The task processed during this iteration is l_task->previous */
               l_task = l_task->next [ K_MK_LIST_SYNC ];

               /* Try to synchronize the task */
               l_localResult = mk_call_synchroniseTask ( p_mkObject, l_task->previous [ K_MK_LIST_SYNC ], p_mkStatus );

               /* If the blocked task has been synchronized */
               if ( l_localResult == K_MK_SYNC_OK )
               {
                  /* If the task must be suspended (it has sent a message and requested its suspension) */
                  if ( ( l_task->previous [ K_MK_LIST_SYNC ]->attribute.state & K_MK_STATE_SUSPENDED ) == K_MK_STATE_SUSPENDED )
                  {
                     /* Designate the blocked task as the task to suspend */
                     p_mkObject = mk_call_swapObj ( l_task->previous [ K_MK_LIST_SYNC ]->svc );

                     /* Suspend the task */
                     mk_call_suspend ( p_mkObject, p_mkStatus );
                  }

                  else
                  {
                     /* Wake up the blocked task */
                     /* A context switch is requested if this task has a higher priority than the current task */
                     mk_call_wakeTask ( l_blockedList, l_task->previous [ K_MK_LIST_SYNC ], p_mkStatus );
                  }
               }

               /* Else if no synchronization is required (the task stays blocked and the next one is examined) */
               else if ( l_localResult == K_MK_SYNC_INHIB )
               {
                  /* Do nothing */
               }

               else
               {
                  /* Note: the K_MK_SYNC_RIGHT case cannot occur because the buffer of the message box is checked */
                  /* before the task is blocked. If the buffer is not valid, the task is never blocked and the system call is cancelled. */
                  /* Trigger the error handler */
                  mk_handler_kernelFault ( K_MK_ERROR_SYNC3, p_mkObject, p_mkStatus );
               }

            /* Loop while the whole list has not been traversed, the list is not empty and the object type requires a full traversal */
            } while ( ( l_task != l_firstTask ) && ( l_blockedList->current != K_MK_NULL ) && ( l_type == K_MK_ID_MASK ) );
         }

         else
         {
            /* Do nothing */
         }
      }

      /* Otherwise if the synchronization object has not been released because of insufficient permissions */
      /* K_MK_SYNC_RIGHT is a code dedicated to message boxes */
      else if ( l_localResult == K_MK_SYNC_RIGHT )
      {
         l_result = K_MK_ERROR_RIGHT;
      }

      /* Otherwise if the synchronization object has not been released because of an invalid parameter */
      /* K_MK_SYNC_PARAM is a code dedicated to pools (corruption of the pool) */
      else if ( l_localResult == K_MK_SYNC_PARAM )
      {
         l_result = K_MK_ERROR_PARAM;
      }

      else
      {
         /* Unexpected code returned by the release function: trigger the error handler */
         mk_handler_kernelFault ( K_MK_ERROR_SYNC2, p_mkObject, p_mkStatus );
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
 * @brief Analyze and configure the system call dedicated to the release of a semaphore (mk_semaphore_release).
 * @details This function checks the semaphore and verifies that a token can be released, selects the
 *          synchronization function (mk_semaphore_lock, applied to the woken task) and the release function
 *          (mk_semaphore_unlock), then launches the generic unblock sequence.
 * @endinternal
 */

static T_mkCode mk_call_handleSemaphore ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkCode l_result;

   /* Retrieve the semaphore instance */
   T_mkSemaphore* l_semaphore = p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ];

   /* Check the validity of the address */
   l_result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkSemaphorePool.semaphore [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_SEMAPHORES,
                                      sizeof ( T_mkSemaphore ), p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ] );

   /* If the semaphore is valid */
   if ( ( l_result == K_MK_OK ) && ( l_semaphore->createByAddr != K_MK_INVALID_HANDLE ) )
   {
      /* If a token can be released */
      if ( ( l_semaphore != K_MK_NULL ) && ( l_semaphore->token != 0 ) )
      {
         /* Configure the function pointers */
         p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_semaphoreToAddr ( mk_semaphore_lock );
         p_mkObject->data [ K_MK_OFFSET_UNSYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_semaphoreToAddr ( mk_semaphore_unlock );

         /* Execute the unblock sequence */
         l_result = mk_call_executeUnblock ( p_mkObject, p_mkStatus );
      }

      else
      {
         /* No token can be released */
         l_result = K_MK_ERROR_TIMEOUT;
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
 * @brief Analyze and configure the system call dedicated to the release of a mutex (mk_mutex_release).
 * @details This function checks the mutex and verifies that it is locked by the current task, selects the
 *          synchronization function (mk_mutex_lock, applied to the woken task, which becomes the new owner)
 *          and the release function (mk_mutex_unlock), then launches the generic unblock sequence.
 * @endinternal
 */

static T_mkCode mk_call_handleMutex ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkCode l_result;

   /* Retrieve the mutex instance */
   T_mkMutex* l_mutex = p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ];

   /* Check the validity of the address */
   l_result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkMutexPool.mutex [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_MUTEX,
                                      sizeof ( T_mkMutex ), ( T_mkAddr ) l_mutex );

   /* If the mutex is valid */
   if ( ( l_result == K_MK_OK ) && ( l_mutex->createByAddr != K_MK_INVALID_HANDLE ) )
   {
      /* If the task owns the mutex and if the mutex is locked */
      if ( ( l_mutex->owner == g_mkScheduler.currentTask ) && ( l_mutex->lock == 1 ) )
      {
         /* Configure the function pointers */
         p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_mutexToAddr ( mk_mutex_lock );
         p_mkObject->data [ K_MK_OFFSET_UNSYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_mutexToAddr ( mk_mutex_unlock );

         /* Execute the unblock sequence */
         l_result = mk_call_executeUnblock ( p_mkObject, p_mkStatus );
      }

      else
      {
         /* The mutex is not locked or is not owned by the current task */
         l_result = K_MK_ERROR_TIMEOUT;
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
 * @brief Analyze and configure the system call dedicated to the release of a pool block (mk_pool_freeSafe).
 * @details This function checks the pool, selects the synchronization function (mk_pool_take, applied to
 *          a task waiting for a block) and the release function (mk_pool_release), then launches the generic
 *          unblock sequence.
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

   /* If the pool is valid */
   if ( ( l_result == K_MK_OK ) && ( l_pool->createByAddr != K_MK_INVALID_HANDLE ) )
   {
      /* Configure the function pointers */
      p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_poolTakeToAddr ( mk_pool_take );
      p_mkObject->data [ K_MK_OFFSET_UNSYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_poolReleaseToAddr ( mk_pool_release );

      /* Execute the unblock sequence */
      l_result = mk_call_executeUnblock ( p_mkObject, p_mkStatus );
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
 * @brief Analyze and configure the system call dedicated to the setting of events (mk_event_set).
 * @details This function checks the event field, selects the synchronization function (mk_event_check,
 *          applied to the tasks waiting for events) and the release function (mk_event_write, which sets the
 *          events), then launches the generic unblock sequence. For event fields of type K_MK_ID_EVENT_MULTI,
 *          all the waiting tasks whose condition is satisfied are woken up.
 * @endinternal
 */

static T_mkCode mk_call_handleEvent ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkCode l_result;

   /* Retrieve the event field instance */
   T_mkEvent* l_event = ( T_mkEvent* ) p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ];

   /* Check the validity of the address */
   l_result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkEventPool.event [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_EVENTS,
                                      sizeof ( T_mkEvent ), p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ] );

   /* If the event field is valid */
   if ( ( l_result == K_MK_OK ) && ( l_event->createByAddr != K_MK_INVALID_HANDLE ) )
   {
      /* Configure the function pointers */
      p_mkObject->data [ K_MK_OFFSET_SYNC_FUNCTION ] =  ( T_mkAddr ) _mk_call_eventToAddr ( mk_event_check );
      p_mkObject->data [ K_MK_OFFSET_UNSYNC_FUNCTION ] = ( T_mkAddr ) _mk_call_eventToAddr ( mk_event_write );

      /* Configure the events to set (the bits covered by K_MK_EVENT_MASK are removed) */
      p_mkObject->data [ K_MK_OFFSET_PARAM_OBJECT ] = ( T_mkAddr ) ( ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_PARAM_OBJECT ] & ( ~K_MK_EVENT_MASK ) ) ;

      /* Execute the unblock sequence */
      l_result = mk_call_executeUnblock ( p_mkObject, p_mkStatus );
   }

   else
   {
      /* Invalid event field address or event field already deleted */
      l_result = K_MK_ERROR_PARAM;
   }

   return ( l_result );
}

/**
 * @internal
 * @brief Process the system calls which release a synchronization object.
 * @details This function is the entry point of the release family of system calls (mutex release,
 *          semaphore release, event set and pool block release). It selects the mk_call_handleXXX function
 *          matching the object type. This function checks the object and fills the SVC object with the
 *          release function and with the synchronization function which will be applied to the tasks
 *          blocked on the object. The generic sequence (mk_call_executeUnblock) then releases the object
 *          and wakes up the blocked tasks which can obtain it, starting with the highest priority one.
 *          The system calls which are not listed (for example, those which only wake up the blocked tasks)
 *          directly execute the generic unblock sequence.
 * @endinternal
 */

void mk_call_unblock ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   /* Initialize the result of the system call */
   p_mkObject->result = K_MK_OK;

   /* If the system call was executed by the mk_mutex_release function */
   if ( p_mkObject->type == K_MK_SYSCALL_UNBLOCK_MUTEX_RELEASE_FUNCTION )
   {
      /* Analyze and configure the attributes of the system call */
      p_mkObject->result = mk_call_handleMutex ( p_mkObject, p_mkStatus );
   }

   /* Otherwise if the system call was executed by the mk_semaphore_release function */
   else if ( p_mkObject->type == K_MK_SYSCALL_UNBLOCK_SEMAPHORE_RELEASE_FUNCTION )
   {
      /* Analyze and configure the attributes of the system call */
      p_mkObject->result = mk_call_handleSemaphore ( p_mkObject, p_mkStatus );
   }

   /* Otherwise if the system call was executed by the mk_event_set function */
   else if ( p_mkObject->type == K_MK_SYSCALL_UNBLOCK_EVENT_SET_FUNCTION )
   {
      /* Analyze and configure the attributes of the system call */
      p_mkObject->result = mk_call_handleEvent ( p_mkObject, p_mkStatus );
   }

   /* Otherwise if the system call was executed by the mk_pool_freeSafe function */
   else if ( p_mkObject->type == K_MK_SYSCALL_UNBLOCK_POOL_FREE_FUNCTION )
   {
      /* Analyze and configure the attributes of the system call */
      p_mkObject->result = mk_call_handlePool ( p_mkObject, p_mkStatus );
   }

   else
   {
      /* Execute the unblock sequence */
      /* The function pointers have already been configured by the caller (mk_call_synchronise, for message boxes) */
      p_mkObject->result = mk_call_executeUnblock ( p_mkObject, p_mkStatus );
   }

   return;
}