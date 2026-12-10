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
* @file mk_pool_init.c
* @brief Definition of the mk_pool_init function.
* @date May 8, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_pool_setAttribute ( T_mkPool* p_mkPool, uint32_t p_mkAreaType, T_mkAddr p_mkAddr, uint32_t p_mkSize, uint32_t p_mkCount )
{
   /* Configure the type of the allocation manager */
   p_mkPool->type = K_MK_ID_POOL | p_mkAreaType;
   /* Configure the size of the fixed-size blocks */
   p_mkPool->size = p_mkSize;
   /* Configure the number of fixed-size blocks that can be allocated */
   p_mkPool->count = p_mkCount;
   /* Configure the total number of fixed-size blocks that can be allocated */
   p_mkPool->number = p_mkCount;
   /* Configure the base address of the allocation manager */
   p_mkPool->baseAddr = p_mkAddr;
   /* Configure the pending list of the allocation manager */
   p_mkPool->pendingList = K_MK_NULL;

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

T_mkCode mk_pool_init ( T_mkPoolArea* p_mkArea, T_mkPool* p_mkPool, uint32_t p_mkAreaType, uint32_t p_mkSize, uint32_t p_mkCount )
{
   T_mkCode l_result = K_MK_OK;
   uint32_t* l_base = 0, *l_next = 0;
   uint64_t l_bytesNeeded = 0, l_bytesAvailable = 0;

   /* If the input parameters are valid */
   if ( ( p_mkArea != K_MK_NULL ) && ( p_mkPool != K_MK_NULL ) && ( p_mkCount != 0 ) && ( p_mkSize != 0 ) )
   {
      /* Initialize the variable containing the base address of the pool */
      l_base = ( uint32_t* ) ( p_mkArea->currentAddr );

      /* If the memory area can be allocated */
      if ( p_mkArea->currentAddr <= p_mkArea->lastAddr )
      {
         /* Verify the user arguments */
         l_bytesNeeded    = ( uint64_t ) 4 * ( uint64_t ) p_mkSize * ( uint64_t ) p_mkCount;
         l_bytesAvailable = ( uint64_t ) ( ( ( uint8_t* ) p_mkArea->lastAddr - ( uint8_t* ) p_mkArea->currentAddr ) + 4 );
         
         /* If the memory area can be allocated */
         if ( l_bytesAvailable >= l_bytesNeeded )
         {
            /* Initialize the attributes of the allocation manager */
            mk_pool_setAttribute ( p_mkPool, p_mkAreaType, p_mkArea->currentAddr, p_mkSize, p_mkCount );

            /* Reset the pool buffer */
            /* Write the value 0xFFFFFFFF to indicate that the synchronization objects have not been created */
            _writeWords ( p_mkArea->currentAddr, 0xFFFFFFFF, p_mkSize * p_mkCount );

            /* Determine the address of the next available block in the memory area */
            p_mkArea->currentAddr = ( uint32_t* ) ( p_mkArea->currentAddr ) + ( p_mkSize * p_mkCount );
            
            /* Chain the fixed-size blocks */
            /* The chain is built directly in the unallocated memory blocks */
            /* For the number of objects to allocate */
            while ( p_mkCount != 0 )
            {
               /* Configure the address of the next element */
               *l_base = ( uint32_t ) l_next;
               /* Update the value of the next element */
               l_next = l_base;
               /* Move to the next element */
               l_base = l_base + p_mkSize;
               /* Decrement the number of objects */
               p_mkCount--;
            }

            /* Configure the address of the first available fixed-size block */
            p_mkPool->current = l_base - p_mkSize;
         }

         else
         {
            l_result = K_MK_ERROR_MALLOC;
         }
      }

      else
      {
         l_result = K_MK_ERROR_MALLOC;
      }
   }

   else
   {
      l_result = K_MK_ERROR_PARAM;
   }

   return ( l_result );
}