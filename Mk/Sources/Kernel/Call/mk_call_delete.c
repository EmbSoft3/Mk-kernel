/**
*
* @copyright Copyright (C) 2020-2026 RENARD Mathieu. All rights reserved.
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
* @file mk_call_delete.c
* @brief Definition of the mk_call_delete function.
* @date August 29, 2020
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_call_wakeFromBlockedList ( T_mkAddr p_mkHandle, uint32_t p_mkStatus )
{
   T_mkTask* l_task;

   /* Retrieve the address of the list of blocked tasks */
   T_mkList* l_list = ( T_mkList* ) ( ( T_mkAddr* ) p_mkHandle + 3 );

   /* While a task is present in the list */
   while ( l_list->current != K_MK_NULL )
   {
      /* Retrieve the address of the current task */
      l_task = l_list->current;

      /* Update the synchronization objects */
      l_task->synchro.object = K_MK_INVALID_HANDLE;

      /* Wake up the blocked task */
      mk_call_wakeTask ( l_list, l_task, p_mkStatus );
   }

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkCode mk_call_deleteObject ( T_mkPool* p_mkPool, T_mkAddr p_mkArea, uint32_t p_mkNumberOfObject, uint32_t p_mkObjectSize, T_mkAddr p_mkHandle, uint32_t p_mkStatus )
{
   T_mkCode l_result;
   uint32_t l_type;

   /* Check the validity of the address */
   l_result = mk_call_isValidHandle ( p_mkArea, p_mkNumberOfObject, p_mkObjectSize, p_mkHandle );

   /* If the instance is valid */
   if ( l_result == K_MK_OK )
   {
      /* Retrieve the type of the synchronization object */
      l_type = mk_call_type ( p_mkHandle );

      /* If the synchronization object has not been destroyed */
      if ( ( T_mkAddr ) ( * ( ( uint32_t* ) p_mkHandle + 1 ) ) != K_MK_INVALID_HANDLE )
      {
         /* Retrieve the execution rights */
         l_type = mk_call_isProtectedObject ( l_type, p_mkStatus );

         /* If the task has sufficient rights to perform the system call */
         if ( l_type == K_MK_AREA_UNPROTECTED )
         {
            /* Deallocate the synchronization object */
            l_result = mk_pool_free ( p_mkPool, p_mkHandle );

            /* If no error occurred */
            if ( l_result == K_MK_OK )
            {
               /* Wake up the blocked tasks */
               mk_call_wakeFromBlockedList ( ( T_mkAddr ) p_mkHandle, p_mkStatus );
               
               /* Reset the object */
               /* The first word must not be erased because the pool has written */
               /* the address of the next block inside it */
               _writeBytes ( ( void_t ) ( ( uint32_t* ) p_mkHandle + 1 ), 0xFF, p_mkObjectSize - 4 );
            }

            else
            {
               /* Do nothing */
            }
         }

         else
         {
            l_result = K_MK_ERROR_RIGHT;
         }
      }

      else
      {
         l_result = K_MK_ERROR_PARAM;
      }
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

static T_mkCode mk_call_deleteMail ( T_mkPool* p_mkPool, T_mkAddr p_mkArea, uint32_t p_mkNumberOfObject, uint32_t p_mkObjectSize, T_mkMail* p_mkMail, uint32_t p_mkStatus )
{
   T_mkCode l_result;
   uint32_t l_type;
   T_mkMailItem* l_previousItem = K_MK_NULL, *l_currentItem = K_MK_NULL;

   /* Check the validity of the address */
   l_result = mk_call_isValidHandle ( p_mkArea, p_mkNumberOfObject, p_mkObjectSize, ( T_mkAddr ) p_mkMail );

   /* If the message box is valid */
   if ( l_result == K_MK_OK )
   {
      /* If the synchronization object has not been destroyed */
      if ( p_mkMail->createByAddr != K_MK_INVALID_HANDLE )
      {
         /* Retrieve the type of the synchronization object */
         l_type = mk_call_type ( ( T_mkAddr ) p_mkMail );
         
         /* Retrieve the execution rights */
         l_type = mk_call_isProtectedObject ( l_type, p_mkStatus );

         /* If the task has sufficient rights to perform the system call */
         if ( l_type == K_MK_AREA_UNPROTECTED )
         {
            /* Deallocate the chain of unused items */
            l_previousItem = p_mkMail->unused.item;
            
            while ( l_previousItem != K_MK_NULL )
            {
               l_currentItem = l_previousItem->next;
               ( void ) mk_pool_free ( &g_mkMailItemPool.pool, ( T_mkAddr ) l_previousItem );
               l_previousItem = l_currentItem;
            } 

            /* Deallocate the chain of used items */
            l_previousItem = p_mkMail->poster.item;
            
            while ( l_previousItem != K_MK_NULL )
            {
               l_currentItem = l_previousItem->next;
               ( void ) mk_pool_free ( &g_mkMailItemPool.pool, ( T_mkAddr ) l_previousItem );
               l_previousItem = l_currentItem;
            } 
            
            /* Deallocate the synchronization object */
            l_result = mk_pool_free ( p_mkPool, ( T_mkAddr ) p_mkMail );

            /* If no error occurred */
            if ( l_result == K_MK_OK )
            {
               /* Wake up the blocked tasks */
               mk_call_wakeFromBlockedList ( ( T_mkAddr ) &p_mkMail->poster, p_mkStatus );
               mk_call_wakeFromBlockedList ( ( T_mkAddr ) &p_mkMail->pender, p_mkStatus );
               
               /* Reset the object */
               /* The first word must not be erased because the pool has written */
               /* the address of the next block inside it */
               _writeBytes ( ( void_t ) ( ( uint32_t* ) p_mkMail + 1 ), 0xFF, p_mkObjectSize - 4 );
            }

            else
            {
               /* Do nothing */
            }
         }

         else
         {
            l_result = K_MK_ERROR_RIGHT;
         }
      }

      else
      {
         l_result = K_MK_ERROR_PARAM;
      }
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

static T_mkCode mk_call_deleteCallbackHandler ( T_mkPool* p_mkPool, T_mkAddr p_mkArea, uint32_t p_mkNumberOfObject, uint32_t p_mkObjectSize, T_mkCallbackHandler* p_mkHandler, uint32_t p_mkStatus )
{
   T_mkCode l_result;
   uint32_t l_type;

   /* Check the validity of the address */
   l_result = mk_call_isValidHandle ( p_mkArea, p_mkNumberOfObject, p_mkObjectSize, ( T_mkAddr ) p_mkHandler );

   /* If the callback handler is valid */
   if ( l_result == K_MK_OK )
   {
      /* Retrieve the type of the synchronization object */
      l_type = mk_call_type ( ( T_mkAddr ) p_mkHandler );

      /* If the synchronization object has not been destroyed */
      if ( ( T_mkAddr ) ( * ( ( uint32_t* ) p_mkHandler + 1 ) ) != K_MK_INVALID_HANDLE )
      {
         /* Retrieve the execution rights */
         l_type = mk_call_isProtectedObject ( l_type, p_mkStatus );

         /* If the task has sufficient rights to perform the system call */
         if ( l_type == K_MK_AREA_UNPROTECTED )
         {
            /* If no callback function is referenced in the handler anymore */
            if ( p_mkHandler->identifier == 0 )
            {
               /* Destroy the event field of the callback handler */
               l_result = mk_call_deleteObject ( &g_mkEventPool.pool, ( T_mkAddr ) &g_mkEventPool.event [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_EVENTS,
                                       sizeof ( T_mkEvent ), ( T_mkAddr ) p_mkHandler->event, p_mkStatus );
               
               /* If no error occurred */
               if ( l_result == K_MK_OK )
               {
                  /* Deallocate the synchronization object */
                  l_result = mk_pool_free ( p_mkPool, ( T_mkAddr ) p_mkHandler );
               }

               else
               {
                  /* Do nothing */
               }
            
               /* If no error occurred */
               if ( l_result == K_MK_OK )
               {
                  /* Reset the object */
                  /* The first word must not be erased because the pool has written */
                  /* the address of the next block inside it */
                  _writeBytes ( ( void_t ) ( ( uint32_t* ) p_mkHandler + 1 ), 0xFF, p_mkObjectSize - 4 );
               }

               else
               {
                  /* Do nothing */
               }
            }
            
            else
            {
               l_result = K_MK_ERROR_PARAM;
            }
         }

         else
         {
            l_result = K_MK_ERROR_RIGHT;
         }
      }

      else
      {
         l_result = K_MK_ERROR_PARAM;
      }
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

static T_mkCode mk_call_deleteCallbackFunction ( T_mkPool* p_mkPool, T_mkAddr p_mkArea, uint32_t p_mkNumberOfObject, uint32_t p_mkObjectSize, T_mkCallback* p_mkFunction, uint32_t p_mkStatus )
{
   T_mkCode l_result;
   T_mkCallbackHandler* l_handler = K_MK_NULL;
   uint32_t l_fieldId = 0;
   uint32_t l_type;

   /* Check the validity of the address */
   l_result = mk_call_isValidHandle ( p_mkArea, p_mkNumberOfObject, p_mkObjectSize, ( T_mkAddr ) p_mkFunction );

   /* If the callback function is valid */
   if ( l_result == K_MK_OK )
   {
      /* Retrieve the type of the synchronization object */
      l_type = mk_call_type ( ( T_mkAddr ) p_mkFunction );

      /* If the synchronization object has not been destroyed */
      if ( ( T_mkAddr ) ( * ( ( uint32_t* ) p_mkFunction + 1 ) ) != K_MK_INVALID_HANDLE )
      {
         /* Retrieve the execution rights */
         l_type = mk_call_isProtectedObject ( l_type, p_mkStatus );

         /* If the task has sufficient rights to perform the system call */
         if ( l_type == K_MK_AREA_UNPROTECTED )
         {
            /* Retrieve the address of the callback handler */
            l_handler = p_mkFunction->handler;

            /* Determine the new value of the field identifying the callback functions */
            /* referenced in a handler */
            l_fieldId = ( uint32_t ) ( l_handler->identifier & ( ~ p_mkFunction->identifier ) );

            /* Deallocate the synchronization object */
            l_result = mk_pool_free ( p_mkPool, ( T_mkAddr ) p_mkFunction );
         
            /* If no error occurred */
            if ( l_result == K_MK_OK )
            {
               /* Update the identification register of the handler */
               l_handler->identifier = l_fieldId;
               
               /* Reset the object */
               /* The first word must not be erased because the pool has written */
               /* the address of the next block inside it */
               _writeBytes ( ( void_t ) ( ( uint32_t* ) p_mkFunction + 1 ), 0xFF, p_mkObjectSize - 4 );
            }

            else
            {
               /* Do nothing */
            }
         }

         else
         {
            l_result = K_MK_ERROR_RIGHT;
         }
      }

      else
      {
         l_result = K_MK_ERROR_PARAM;
      }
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

static T_mkCode mk_call_deleteMutex ( T_mkPool* p_mkPool, T_mkAddr p_mkArea, uint32_t p_mkNumberOfObject, uint32_t p_mkObjectSize, T_mkMutex* p_mkMutex, uint32_t p_mkStatus )
{
   T_mkCode l_result;
   uint32_t l_type;

   /* Check the validity of the address */
   l_result = mk_call_isValidHandle ( p_mkArea, p_mkNumberOfObject, p_mkObjectSize, ( T_mkAddr ) p_mkMutex );

   /* If the mutex is valid */
   if ( l_result == K_MK_OK )
   {
      /* Retrieve the type of the synchronization object */
      l_type = mk_call_type ( ( T_mkAddr ) p_mkMutex );

      /* If the synchronization object has not been destroyed */
      if ( ( T_mkAddr ) ( * ( ( uint32_t* ) p_mkMutex + 1 ) ) != K_MK_INVALID_HANDLE )
      {
         /* Retrieve the execution rights */
         l_type = mk_call_isProtectedObject ( l_type, p_mkStatus );

         /* If the task has sufficient rights to perform the system call */
         if ( l_type == K_MK_AREA_UNPROTECTED )
         {
            /* If the mutex is not locked */
            if ( p_mkMutex->lock == 0 )
            {
               /* Deallocate the synchronization object */
               l_result = mk_pool_free ( p_mkPool, ( T_mkAddr ) p_mkMutex );
            
               /* If no error occurred */
               if ( l_result == K_MK_OK )
               {
                  /* Reset the object */
                  /* The first word must not be erased because the pool has written */
                  /* the address of the next block inside it */
                  _writeBytes ( ( void_t ) ( ( uint32_t* ) p_mkMutex + 1 ), 0xFF, p_mkObjectSize - 4 );
               }

               else
               {
                  /* Do nothing */
               }
            }
            
            else
            {
               l_result = K_MK_ERROR_PARAM;
            }
         }

         else
         {
            l_result = K_MK_ERROR_RIGHT;
         }
      }

      else
      {
         l_result = K_MK_ERROR_PARAM;
      }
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

void mk_call_delete ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   /* If a pool must be destroyed */
   if ( p_mkObject->type == K_MK_SYSCALL_DELETE_POOL_FUNCTION )
   {
      p_mkObject->result = mk_call_deleteObject ( &g_mkAreaPool.pool, ( T_mkAddr ) &g_mkAreaPool.poolArea [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_POOLS,
                           sizeof ( T_mkPool ), p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ], p_mkStatus );
   }

   /* Else if a message box must be destroyed */
   else if ( p_mkObject->type == K_MK_SYSCALL_DELETE_MAIL_FUNCTION )
   {
      p_mkObject->result = mk_call_deleteMail ( &g_mkMailPool.pool, ( T_mkAddr ) &g_mkMailPool.mail [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_MAILS,
                           sizeof ( T_mkMail ), p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ], p_mkStatus );
   }

   /* Else if an event field must be destroyed */
   else if ( p_mkObject->type == K_MK_SYSCALL_DELETE_EVENT_FUNCTION )
   {
      p_mkObject->result = mk_call_deleteObject ( &g_mkEventPool.pool, ( T_mkAddr ) &g_mkEventPool.event [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_EVENTS,
                           sizeof ( T_mkEvent ), p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ], p_mkStatus );
   }

   /* Else if a mutex must be destroyed */
   else if ( p_mkObject->type == K_MK_SYSCALL_DELETE_MUTEX_FUNCTION )
   {
      p_mkObject->result = mk_call_deleteMutex ( &g_mkMutexPool.pool, ( T_mkAddr ) &g_mkMutexPool.mutex [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_MUTEX,
                           sizeof ( T_mkMutex ), p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ], p_mkStatus );
   }

   /* Else if a semaphore must be destroyed */
   else if ( p_mkObject->type == K_MK_SYSCALL_DELETE_SEMAPHORE_FUNCTION )
   {
      p_mkObject->result = mk_call_deleteObject ( &g_mkSemaphorePool.pool, ( T_mkAddr ) &g_mkSemaphorePool.semaphore [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_SEMAPHORES,
                           sizeof ( T_mkSemaphore ), p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ], p_mkStatus );
   }

   /* Else if a callback handler must be destroyed */
   else if ( p_mkObject->type == K_MK_SYSCALL_DELETE_CALLBACK_HANDLER_FUNCTION )
   {
      p_mkObject->result = mk_call_deleteCallbackHandler ( &g_mkCallbackHandlerPool.pool, ( T_mkAddr ) &g_mkCallbackHandlerPool.handler [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_CALLBACK_HANDLERS,
                            sizeof ( T_mkCallbackHandler ), p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ], p_mkStatus );

   }

   /* Else if a callback function must be destroyed */
   else if ( p_mkObject->type == K_MK_SYSCALL_DELETE_CALLBACK_FUNCTION )
   {
      p_mkObject->result = mk_call_deleteCallbackFunction ( &g_mkCallbackFunctionPool.pool, ( T_mkAddr ) &g_mkCallbackFunctionPool.callback [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_CALLBACK_FUNCTIONS,
                           sizeof ( T_mkCallback ), ( T_mkAddr ) p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ], p_mkStatus );
   }

   else
   {
      /* Do nothing */
   }

   return;
}