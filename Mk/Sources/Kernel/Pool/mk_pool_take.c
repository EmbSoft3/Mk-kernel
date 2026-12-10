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
* @file mk_pool_take.c
* @brief Definition of the mk_pool_take function.
* @date July 22, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

uint32_t mk_pool_take ( T_mkTask* p_mkTask, T_mkPool* p_mkPool, T_mkAddr p_mkUnused1, T_mkAddr* p_mkResult, uint32_t p_mkUnused2 )
{
   uint32_t l_result = K_MK_SYNC_KO;
   T_mkCode l_localResult = K_MK_OK;
   T_mkAddr l_nextBlocAddr = K_MK_NULL;

   /* These parameters are present for the compatibility of the */
   /* synchronization functions */
   ( void ) p_mkUnused1;
   ( void ) p_mkUnused2;

   /* If at least one element is available */
   if ( p_mkPool->current != K_MK_NULL )
   {
      /* As the pool buffer can be non-privileged, it is necessary to verify that the address of the next */
      /* block is still in the buffer */
      /* Retrieve the address of the next location */
      l_nextBlocAddr = ( T_mkAddr ) ( ( * ( uint32_t* ) p_mkPool->current ) );
      
      /* If the block was the last one available, the address points to K_MK_NULL */
      /* The validity of the address is therefore not verified */
      if ( l_nextBlocAddr != K_MK_NULL )
      {
         /* Check the validity of the address */
         l_localResult = mk_call_isValidHandle ( p_mkPool->baseAddr, p_mkPool->number, ( p_mkPool->size << 2 ), l_nextBlocAddr );
      }

      else
      {
         /* Do nothing */
      }

      /* If the address of the next block is valid */
      if ( l_localResult == K_MK_OK )
      {
         /* The result is not written in the user variable but in p_mkObject->handle */
         *p_mkResult = p_mkPool->current;
         /* Update the block pointer with the address of the next available block */
         p_mkPool->current = l_nextBlocAddr;
         /* Update the number of available memory blocks in the pool */
         p_mkPool->count = ( uint32_t ) ( p_mkPool->count - 1 );
         /* Update the synchronization pointer */
         p_mkTask->synchro.object = ( T_mkAddr ) p_mkPool;

         l_result = K_MK_SYNC_OK;
      }

      else
      {
         l_result = K_MK_SYNC_PARAM;
      }      
   }

   else
   {
      /* The result is not written in the user variable but in p_mkObject->handle */
      *p_mkResult = K_MK_NULL;
      /* Update the synchronization pointer */
      p_mkTask->synchro.object = K_MK_NULL;
      /* Save the address of the message */
      p_mkTask->synchro.message = ( T_mkAddr ) ( p_mkResult );
   }

   return ( l_result );
}