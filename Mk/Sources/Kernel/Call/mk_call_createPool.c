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
* @file mk_call_createPool.c
* @brief Definition of the mk_call_createPool function.
* @date August 23, 2020
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_call_initPool ( T_mkPool* p_mkPool, T_mkPoolArea* p_mkArea, uint32_t p_mkAreaType, uint32_t p_mkSize, uint32_t p_mkCount )
{
   /* Configure the type of the pool */
   p_mkPool->type = K_MK_ID_POOL | ( p_mkAreaType & K_MK_AREA_PROTECTED );

   /* Configure the address of the owner of the pool */
   p_mkPool->createByAddr = g_mkScheduler.currentTask->owner;

   /* Configure the size of the blocks of the pool */
   p_mkPool->size = p_mkSize;

   /* Configure the number of blocks which can be allocated in the pool */
   p_mkPool->count = p_mkCount;

   /* Configure the total number of blocks which can be allocated in the pool */
   p_mkPool->number = p_mkCount;

   /* Configure the base address of the pool */
   p_mkPool->baseAddr = p_mkArea->currentAddr;

   /* Configure the pending list of the pool */
   p_mkPool->pendingList = K_MK_NULL;

   /* Configure the first element of the pool */
   p_mkPool->current =  ( ( uint32_t* ) p_mkArea->currentAddr + ( uint32_t ) ( ( p_mkCount - 1 ) * p_mkSize ) );

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_createPool ( T_mkSVCObject* p_mkObject )
{
   T_mkPool* l_pool = K_MK_NULL;

   /* Retrieve the address of the memory area associated with the pool */
   T_mkPoolArea* l_area = p_mkObject->data [ K_MK_OFFSET_AREA ];
   uint64_t l_bytesNeeded = 0, l_bytesAvailable = 0;
   uint32_t l_privilegedArea;

   /* Retrieve the characteristics of the pool */
   uint32_t l_type = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_AREA_TYPE ];
   uint32_t l_size = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_CHUNK_SIZE ];
   uint32_t l_count = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_CHUNK_COUNT ];

   /* Retrieve the execution level of the current task */
   uint32_t l_right = _mk_scheduler_privileged ( );

   p_mkObject->result = K_MK_OK;

   /* If the input parameters are valid */
   if ( ( l_area != K_MK_NULL ) && ( l_count != 0 ) && ( l_size != 0 ) )
   {
      /* Retrieve the type of the area where the pool will be created */
      l_privilegedArea  = _mk_memory_isPrivilegedArea ( ( uint8_t* ) l_area );
      l_privilegedArea |= _mk_memory_isPrivilegedArea ( ( uint8_t* ) l_area + sizeof ( T_mkPoolArea ) - 1 );
      
      /* If the argument provided by the user is in a non-privileged area */
      if ( l_privilegedArea != K_MK_AREA_PROTECTED )
      {
         l_privilegedArea |= _mk_memory_isPrivilegedArea ( ( uint8_t* ) l_area->currentAddr );
         l_privilegedArea |= _mk_memory_isPrivilegedArea ( ( uint8_t* ) l_area->lastAddr );
      }
      
      else
      {
         /* Do nothing */
      }  
      
      /* If the system call was performed by a non-privileged task and if the pool is protected or its buffer is in privileged memory */
      if ( ( l_right == K_MK_MODE_THREAD ) && 
         ( ( l_privilegedArea != K_MK_AREA_UNPROTECTED ) || ( ( l_type & K_MK_AREA_PROTECTED ) == K_MK_AREA_PROTECTED ) ) )
      {
         /* Trigger the routine handling the rights errors */
         mk_handler_rightFault ( );

         p_mkObject->result = K_MK_ERROR_RIGHT;
      }

      else
      {
         /* If the memory area can be allocated */
         if ( l_area->currentAddr <= l_area->lastAddr )
         {
            /* Check the arguments provided by the user */
            l_bytesNeeded    = ( uint64_t ) 4 * ( uint64_t ) l_size * ( uint64_t ) l_count;
            l_bytesAvailable = ( uint64_t ) ( ( ( uint8_t* ) l_area->lastAddr - ( uint8_t* ) l_area->currentAddr ) + 4 );

            /* If the memory area can be allocated */
            if ( l_bytesAvailable >= l_bytesNeeded )
            {
               /* Allocate a pool in the privileged space */
               l_pool = mk_pool_alloc ( &g_mkAreaPool.pool, K_MK_POOL_CLEAR );

               /* If no error occurred */
               if ( l_pool != K_MK_NULL )
               {
                  /* Initialize the pool */
                  mk_call_initPool ( l_pool, l_area, l_type, l_size, l_count );
               }

               else
               {
                  p_mkObject->result = K_MK_ERROR_MALLOC;
               }
            }

            else
            {
               p_mkObject->result = K_MK_ERROR_PARAM;
            }
         }

         else
         {
            p_mkObject->result = K_MK_ERROR_PARAM;
         }
      }
  }

   else
   {
      p_mkObject->result = K_MK_ERROR_PARAM;
   }

   /* Write the result */
   p_mkObject->handle = ( T_mkAddr ) l_pool;

   return;
}