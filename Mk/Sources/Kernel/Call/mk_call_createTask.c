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
* @file mk_call_create.c
* @brief Definition of the mk_call_createTask function.
* @date June 30, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_call_checkRight ( T_mkSVCObject* p_mkObject, T_mkTask* p_mkTask, uint32_t p_mkStatus )
{
   /* This function can be executed from an interrupt vector or from a running task */
   /* The privileged type is checked as follows: */

   /* If this function is executed from an interrupt vector, the privileged type is transmitted to the */
   /* new task unconditionally */

   /* Otherwise, the kernel assigns the privileged type to the new task only if the current task is of */
   /* privileged type */

   /* The truth table is as follows, with "CURRENT_TASK", the right of the creating task, "NEW_TASK", the */
   /* right requested for the new task, "RESULT", the right assigned to the new task. */

   /* |   CURRENT_TASK    |   ISR   |      NEW_TASK      |       RESULT        | */

   /* |  NON_PRIVILEGED   |   NO    |   NON_PRIVILEGED   |   NON_PRIVILEGED    | */
   /* |  NON_PRIVILEGED   |   NO    |     PRIVILEGED     |   NON_PRIVILEGED    | */
   /* |    PRIVILEGED     |   NO    |   NON_PRIVILEGED   |   NON_PRIVILEGED    | */
   /* |    PRIVILEGED     |   NO    |     PRIVILEGED     |     PRIVILEGED      | */

   /* |  NON_PRIVILEGED   |   YES   |   NON_PRIVILEGED   |   NON_PRIVILEGED    | */
   /* |  NON_PRIVILEGED   |   YES   |     PRIVILEGED     |     PRIVILEGED      | */
   /* |    PRIVILEGED     |   YES   |   NON_PRIVILEGED   |   NON_PRIVILEGED    | */
   /* |    PRIVILEGED     |   YES   |     PRIVILEGED     |     PRIVILEGED      | */


   /* Retrieve the execution level of the current task */
   uint32_t l_right = _mk_scheduler_privileged ( );

   /* Update the type of the task */
   p_mkTask->attribute.type = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_TYPE ];

   /* If the system call was not triggered from an interrupt vector and if a non-privileged task attempts to create */
   /* a privileged task */
   if ( ( p_mkStatus == K_MK_ISR_NO ) && ( l_right == K_MK_MODE_THREAD ) )
   {
      /* Remove the privileged right */
      p_mkTask->attribute.type &= ( uint32_t ) ( ~K_MK_TYPE_PRIVILEGED );
   }

   else
   {
      /* Do nothing */
   }

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkCode mk_call_createStack ( T_mkTask* p_mkTask, uint32_t p_mkType, uint32_t* p_mkStackAddr, uint32_t p_mkStackSize, uint32_t p_mkStatus )
{
   T_mkCode l_result = K_MK_OK;
   T_mkPool* l_pool = ( T_mkPool* ) ( p_mkStackAddr );
   uint32_t l_privilegedArea = 0, l_right = 0;
   uint64_t l_startAddr = 0, l_lastAddr = 0;

   /* Retrieve the execution level of the current task */
   l_right = _mk_scheduler_privileged ( );

   /* If the stack must be allocated dynamically */
   if ( ( p_mkType & K_MK_TYPE_DYNAMIC ) == K_MK_TYPE_DYNAMIC )
   {
      /* If a non-privileged task attempts to access a protected pool */
      if ( ( p_mkStatus == K_MK_ISR_NO ) && 
           ( l_right == K_MK_MODE_THREAD ) && ( ( l_pool->type & K_MK_AREA_PROTECTED ) == K_MK_AREA_PROTECTED ) )
      {
         /* Trigger the routine handling the rights errors */
         mk_handler_rightFault ( );

         l_result = K_MK_ERROR_RIGHT;
      }

      else
      {
         /* Retrieve the address of the stack */
         p_mkStackAddr = mk_pool_alloc ( l_pool, K_MK_POOL_NO_CLEAR );

         /* If the dynamic allocation succeeded */
         if ( p_mkStackAddr != K_MK_NULL )
         {
            /* Write the address of the pool */
            p_mkTask->pool = l_pool;

            /* Initialize the stack */
            l_result = mk_stack_create ( ( T_mkStack* ) &p_mkTask->stack, p_mkType & K_MK_TYPE_FLOATING , p_mkStackAddr, l_pool->size );
         }

         else
         {
            l_result = K_MK_ERROR_MALLOC;
         }
      }
   }

   else
   {
      /* If the parameters are valid */
      if ( ( p_mkStackAddr != K_MK_NULL ) && ( p_mkStackSize != 0 ) )
      {
         /* Determine the start and end addresses of the stack */
         l_startAddr = ( uint64_t ) ( uint32_t ) p_mkStackAddr;
         l_lastAddr = l_startAddr + 4 * ( ( uint64_t ) p_mkStackSize - 1 );

         /* If the stack size does not cause an overflow of the memory space */
         if ( l_lastAddr < 0x100000000 )
         {
            /* Retrieve the type of the area where the stack will be created */
            l_privilegedArea  = _mk_memory_isPrivilegedArea ( ( uint8_t* ) p_mkStackAddr );
            l_privilegedArea |= _mk_memory_isPrivilegedArea ( ( uint8_t* ) p_mkStackAddr + ( p_mkStackSize << 2 ) - 1 );
            
            /* If a non-privileged task attempts to access a privileged area */
            if ( ( p_mkStatus == K_MK_ISR_NO ) && ( l_right == K_MK_MODE_THREAD ) && ( l_privilegedArea == K_MK_AREA_PROTECTED ) )
            {
               /* Trigger the routine handling the rights errors */
               mk_handler_rightFault ( );

               l_result = K_MK_ERROR_RIGHT;
            }

            else
            {
               /* Initialize the stack */
               l_result = mk_stack_create ( ( T_mkStack* ) &p_mkTask->stack, p_mkType & K_MK_TYPE_FLOATING , p_mkStackAddr, p_mkStackSize );
            }
         }

         else
         {
            l_result = K_MK_ERROR_PARAM;
         }
      }

      else
      {
         l_result = K_MK_ERROR_PARAM;
      }      
   }

   /* If an error occurred */
   if ( l_result != K_MK_OK )
   {
      /* Free the memory allocated by the task */
      ( void ) mk_pool_free ( ( T_mkPool* ) &g_mkTaskPool.pool, ( T_mkAddr ) p_mkTask );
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

static void mk_call_executeCreate ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkCode l_result;

   /* Retrieve the maximum priority level of the scheduler */
   uint32_t l_priority = _mk_scheduler_priority ( );

   /* Allocate a new task */
   T_mkTask* l_task = mk_pool_alloc ( &g_mkTaskPool.pool, K_MK_POOL_CLEAR );

   /* If the task has been allocated */
   if ( l_task != K_MK_NULL )
   {
      /* Copy the attributes of the task */
      l_task->attribute.identifier = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_ID ];
      l_task->attribute.priority = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_PRIORITY ];
      l_task->attribute.currentPriority = l_task->attribute.priority;
      l_task->attribute.state = K_MK_STATE_READY;

      /* Copy the attributes of the routine */
      l_task->function.address = ( T_mkAddress ) _mk_call_addrToFunc ( p_mkObject->data [ K_MK_OFFSET_FUNCTION ] );
      l_task->function.argument = ( T_mkAddr ) p_mkObject->data [ K_MK_OFFSET_ARG ];

      /* Configure the object pointers */
      l_task->synchro.object  = K_MK_NULL;
      l_task->synchro.mutex   = K_MK_NULL;
      l_task->synchro.message = K_MK_NULL;
      l_task->synchro.event   = 0;

      /* Initialize the pool pointer */
      l_task->pool = K_MK_NULL;

      /* If the current task has an owner and if the system call was not performed */
      /* from an interrupt vector */
      if ( ( g_mkScheduler.currentTask->owner != K_MK_NULL ) && ( p_mkStatus == K_MK_ISR_NO ) )
      {
         /* The new task must have the same owner as the creating task */
         l_task->owner = ( T_mkAddr ) g_mkScheduler.currentTask->owner;
      }

      else
      {
         /* Configure the owner of the task */
         l_task->owner = ( T_mkAddr ) p_mkObject->data [ K_MK_OFFSET_OWNER ];
      }

      /* Configure the "next" list pointers */
      l_task->next [ K_MK_LIST_TASK ] = l_task;
      l_task->next [ K_MK_LIST_SYNC ] = l_task;

      /* Configure the "previous" list pointers */
      l_task->previous [ K_MK_LIST_TASK ] = l_task;
      l_task->previous [ K_MK_LIST_SYNC ] = l_task;

      /* Configure the timing data */
      l_task->tick.count = 0;
      l_task->tick.timeout = 0;
      l_task->tick.refTime = g_mkScheduler.tickRegister;

      /* Configure the load data */
      l_task->load.value = 0;
      l_task->load.lastValue = 0;

      /* Configure the rights of the task */
      mk_call_checkRight ( p_mkObject, l_task, p_mkStatus );

      /* Configure the stack */
      l_result = mk_call_createStack ( l_task, l_task->attribute.type, p_mkObject->data [ K_MK_OFFSET_STACK_BUF ],
                                       ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_STACK_SIZE ], p_mkStatus );

      /* If the stack configuration succeeded */
      if ( l_result == K_MK_OK )
      {
         /* Configure the SVC pointer */
         l_task->svc = l_task->stack.base - ( K_MK_SVC_OBJECT_FULL_SIZE >> 2 );

         /* Initialize the context of the task */
         /* The context can be of two types (floating, non-floating). */
         _mk_scheduler_create ( l_task, l_task->attribute.type );

         /* Add the task to the ready list */
         mk_list_add ( &g_mkScheduler.readyList [ l_task->attribute.priority ], l_task );

         /* Update the priority register of the scheduler */
         g_mkScheduler.priorityRegister |= ( uint32_t ) ( 1 << ( l_task->attribute.priority - 1 ) );

         /* Increment the number of active tasks */
         g_mkScheduler.taskCounter++;

         /* Write the address of the allocated task */
         p_mkObject->handle = ( T_mkAddr ) l_task;

         /* If the kernel is started and if a context switch must be performed */
         if ( ( g_mkScheduler.statusRegister.started == 1 ) && ( l_priority < l_task->attribute.priority ) )
         {
            /* Trigger a context switch */
            mk_scheduler_pend ( p_mkStatus );
         }

         else
         {
            /* Do nothing */
         }
      }

      else
      {
         /* Reset the address of the task (the stack creation failed) */
         p_mkObject->handle = K_MK_NULL;

         /* Execute the error handler */
         mk_handler_kernelFault ( K_MK_ERROR_ALLOC_STACK, p_mkObject, p_mkStatus );
      }
   }

   /* No memory is available anymore for the creation of the new task */
   else
   {
      /* Execute the error handler */
      mk_handler_kernelFault ( K_MK_ERROR_ALLOC_TASK, p_mkObject, p_mkStatus );
   }

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_createTask ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   T_mkAddr l_task;
   T_mkAddr l_stack = K_MK_NOT_NULL;

   /* Retrieve the address of the pool associated with the task */
   T_mkPool* l_pool = p_mkObject->data [ K_MK_OFFSET_STACK_BUF ];

   /* Retrieve the type of the task */
   uint32_t l_type = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_TYPE ];

   p_mkObject->result = K_MK_OK;

   /* If the stack must be allocated dynamically */
   if ( ( l_pool != K_MK_NULL ) && ( l_type & K_MK_TYPE_DYNAMIC ) == K_MK_TYPE_DYNAMIC )
   {
      /* Check the validity of the address */
      p_mkObject->result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkAreaPool.poolArea [ 0 ], 
         K_MK_SCHEDULER_MAX_NUMBER_OF_POOLS, sizeof ( T_mkPool ), ( T_mkAddr ) l_pool );
      
      /* If the pool specified by the user is valid */
      if ( p_mkObject->result == K_MK_OK )
      {
         /* Analyze the amount of memory available in the stack pool */
         l_stack = mk_pool_available ( l_pool );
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

   /* If the pool specified by the user is valid */
   if ( p_mkObject->result == K_MK_OK )
   {
      /* Analyze the amount of memory available in the task pool */
      l_task = mk_pool_available ( &g_mkTaskPool.pool );

      /* If a task can be allocated dynamically */
      if ( ( l_task != K_MK_NULL ) && ( l_stack != K_MK_NULL ) )
      {
         /* Execute the task creation sequence */
         mk_call_executeCreate ( p_mkObject, p_mkStatus );
      }

      else
      {
         p_mkObject->result = K_MK_ERROR_MALLOC;
      }
   }

   else
   {
      /* Do nothing */
   }   

   return;
}