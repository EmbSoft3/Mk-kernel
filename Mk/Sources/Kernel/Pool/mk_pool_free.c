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
* @file mk_pool_free.c
* @brief Definition of the mk_pool_free function.
* @date May 8, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

T_mkCode mk_pool_free ( T_mkPool* p_mkPool, T_mkAddr p_mkAddr )
{
   T_mkCode l_result = K_MK_OK;
   uint32_t* l_next = ( uint32_t* ) p_mkAddr, l_right, l_isr;

   /* If the parameters are valid */
   if ( ( p_mkPool != K_MK_NULL ) && ( p_mkAddr != K_MK_NULL ) )
   {
      /* Retrieve the interrupt status */
      l_isr = mk_scheduler_isr ( ); 

      /* Retrieve the execution rights */
      l_right = _mk_scheduler_privileged ( );

      /* If the task has sufficient rights to perform the system call */
      /* or if this function is executed from an interrupt vector */
      if ( ( l_isr != K_MK_ISR_NO ) || ( l_right == K_MK_MODE_HANDLER ) || ( ( l_right == K_MK_MODE_THREAD ) &&
         ( ( p_mkPool->type & K_MK_AREA_PROTECTED ) == K_MK_AREA_UNPROTECTED ) ) )
      {
         /* Check the validity of the address */
         l_result = mk_call_isValidHandle ( p_mkPool->baseAddr, p_mkPool->number, 
            ( p_mkPool->size << 2 ), p_mkAddr );
         
         /* If the memory to free is in the pool buffer with the correct alignment */
         if ( l_result == K_MK_OK )
         {
            /* Add the memory block at the head of the chain */
            *l_next = ( uint32_t ) ( p_mkPool->current );
            /* Update the head element */
            p_mkPool->current = p_mkAddr;
            /* Update the number of available memory blocks in the pool */
            p_mkPool->count = ( uint32_t ) ( p_mkPool->count + 1 );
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

   return ( l_result );
}