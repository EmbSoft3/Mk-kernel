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
* @file mk_memory_task_init.c
* @brief Definition of the mk_memory_init function.
* @date June 16, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkCode mk_memory_initPool ( T_mkPoolArea* p_mkArea, T_mkPool* p_mkPool, T_mkAddr p_mkAreaBaseAddr, uint32_t p_mkSize, uint32_t p_mkNumber )
{
   T_mkCode l_result;

   /* Initialize the memory area */
   l_result = mk_pool_initArea ( p_mkArea, p_mkAreaBaseAddr, p_mkSize * p_mkNumber );

   /* If the initialization of the memory area succeeded */
   if ( l_result == K_MK_OK )
   {
      /* Create the dynamic allocation manager */
      l_result = mk_pool_init ( p_mkArea, p_mkPool, K_MK_AREA_PROTECTED, p_mkSize , p_mkNumber );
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

static void mk_memory_task_init ( void )
{
   uint32_t l_counter;

   /* For the number of tasks to create */
   for ( l_counter = 0 ; l_counter < K_MK_SCHEDULER_MAX_NUMBER_OF_TASKS ; l_counter++ )
   {
      /* Configure the state of the task */
      g_mkTaskPool.task [ l_counter ].attribute.state = K_MK_STATE_DELETED;
   }

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

T_mkCode mk_memory_init ( void )
{
   T_mkCode l_result;

   /* Initialize the kernel tasks */
   l_result = mk_memory_initPool ( &g_mkTaskPool.area, &g_mkTaskPool.pool, ( T_mkAddr ) &g_mkTaskPool.task [ 0 ], ( sizeof ( T_mkTask ) >> 2 ), K_MK_SCHEDULER_MAX_NUMBER_OF_TASKS );

   /* If no error occurred */
   if ( l_result == K_MK_OK )
   {
      /* Set the allocated tasks to the 'Deleted' state */
      mk_memory_task_init ( );

      /* Initialize the kernel dynamic allocation managers */
      l_result = mk_memory_initPool ( &g_mkAreaPool.area, &g_mkAreaPool.pool, ( T_mkAddr ) &g_mkAreaPool.poolArea [ 0 ], ( sizeof ( T_mkPool ) >> 2 ), K_MK_SCHEDULER_MAX_NUMBER_OF_POOLS );

      /* If no error occurred */
      if ( l_result == K_MK_OK )
      {
         /* Initialize the kernel message boxes */
         l_result = mk_memory_initPool ( &g_mkMailPool.area, &g_mkMailPool.pool, ( T_mkAddr ) &g_mkMailPool.mail [ 0 ], ( sizeof ( T_mkMail ) >> 2 ), K_MK_SCHEDULER_MAX_NUMBER_OF_MAILS );
      }

      else
      {
         /* Do nothing */
      }

      /* If no error occurred */
      if ( l_result == K_MK_OK )
      {
         /* Initialize the kernel message box items */
         l_result = mk_memory_initPool ( &g_mkMailItemPool.area, &g_mkMailItemPool.pool, ( T_mkAddr ) &g_mkMailItemPool.item [ 0 ], ( sizeof ( T_mkMailItem ) >> 2 ), K_MK_SCHEDULER_MAX_NUMBER_OF_ITEMS );
      }

      else
      {
         /* Do nothing */
      }

      /* If no error occurred */
      if ( l_result == K_MK_OK )
      {
         /* Initialize the kernel event fields */
         l_result = mk_memory_initPool ( &g_mkEventPool.area, &g_mkEventPool.pool, ( T_mkAddr ) &g_mkEventPool.event [ 0 ], ( sizeof ( T_mkEvent ) >> 2 ), K_MK_SCHEDULER_MAX_NUMBER_OF_EVENTS );
      }

      else
      {
         /* Do nothing */
      }
            
      /* If no error occurred */
      if ( l_result == K_MK_OK )
      {
         /* Initialize the kernel mutexes */
         l_result = mk_memory_initPool ( &g_mkMutexPool.area, &g_mkMutexPool.pool, ( T_mkAddr ) &g_mkMutexPool.mutex [ 0 ], ( sizeof ( T_mkMutex ) >> 2 ), K_MK_SCHEDULER_MAX_NUMBER_OF_MUTEX );
      }

      else
      {
         /* Do nothing */
      }

      /* If no error occurred */
      if ( l_result == K_MK_OK )
      {
         /* Initialize the kernel semaphores */
         l_result = mk_memory_initPool ( &g_mkSemaphorePool.area, &g_mkSemaphorePool.pool, ( T_mkAddr ) &g_mkSemaphorePool.semaphore [ 0 ], ( sizeof ( T_mkSemaphore ) >> 2 ), K_MK_SCHEDULER_MAX_NUMBER_OF_SEMAPHORES );
      }

      else
      {
         /* Do nothing */
      }

      /* If no error occurred */
      if ( l_result == K_MK_OK )
      {
         /* Initialize the kernel callback functions */
         l_result = mk_memory_initPool ( &g_mkCallbackFunctionPool.area, &g_mkCallbackFunctionPool.pool, ( T_mkAddr ) &g_mkCallbackFunctionPool.callback [ 0 ], ( sizeof ( T_mkCallback ) >> 2 ), K_MK_SCHEDULER_MAX_NUMBER_OF_CALLBACK_FUNCTIONS );
      }

      else
      {
         /* Do nothing */
      }

      /* If no error occurred */
      if ( l_result == K_MK_OK )
      {
         /* Initialize the kernel callback handlers */
         l_result = mk_memory_initPool ( &g_mkCallbackHandlerPool.area, &g_mkCallbackHandlerPool.pool, ( T_mkAddr ) &g_mkCallbackHandlerPool.handler [ 0 ], ( sizeof ( T_mkCallbackHandler ) >> 2 ), K_MK_SCHEDULER_MAX_NUMBER_OF_CALLBACK_HANDLERS );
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

   return ( l_result );
}