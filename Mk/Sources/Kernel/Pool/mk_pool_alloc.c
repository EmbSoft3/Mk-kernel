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
* @file mk_pool_alloc.c
* @brief Definition of the mk_pool_alloc function.
* @date May 8, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

T_mkAddr mk_pool_alloc ( T_mkPool* p_mkPool, uint32_t p_mkClear )
{
   T_mkAddr l_result = K_MK_NULL;
   T_mkCode l_localResult = K_MK_OK;
   T_mkAddr l_tmp = K_MK_NULL;
   uint32_t l_counter, l_right, l_isr;

   /* If at least one element is available */
   if ( ( p_mkPool != K_MK_NULL ) && ( p_mkPool->current != K_MK_NULL ) && ( p_mkPool->count != 0 ) )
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
         /* As the pool buffer can be non-privileged, it is necessary to verify that the address of the next */
         /* block is still in the buffer */
         /* Retrieve the address of the next location */
         l_tmp = ( uint32_t* ) ( * ( ( uint32_t* ) p_mkPool->current ) );

         /* If the block was the last one available, the address points to K_MK_NULL */
         /* The validity of the address is therefore not verified */
         if ( l_tmp != K_MK_NULL )
         {
            /* Check the validity of the address */
            l_localResult = mk_call_isValidHandle ( p_mkPool->baseAddr, p_mkPool->number, ( p_mkPool->size << 2 ), l_tmp );
         }

         else
         {
            /* Do nothing */
         }

         /* If the address of the next block is valid */
         if ( l_localResult == K_MK_OK )
         {
            /* Reset the allocated memory chunk */
            for ( l_counter = 0 ; ( l_counter < p_mkPool->size ) && ( p_mkClear == K_MK_POOL_CLEAR ) ; l_counter++ )
            {
               /* Clear the current word */
               *( ( uint32_t* ) p_mkPool->current + l_counter ) = 0;
            }

            /* Update the result */
            l_result = ( uint32_t* ) p_mkPool->current;
            /* Update the current pointer to next bloc */
            p_mkPool->current = l_tmp;
            /* Update the number of available memory blocks in the pool */
            p_mkPool->count = ( uint32_t ) ( p_mkPool->count - 1 );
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
      /* Do nothing */
   }

   return ( l_result );
}