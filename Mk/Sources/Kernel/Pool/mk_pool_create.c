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
* @file mk_pool_create.c
* @brief Definition of the mk_pool_create function.
* @date August 23, 2020
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkSVCObject* mk_pool_call ( T_mkPoolArea* p_mkArea, uint32_t p_mkAreaType, uint32_t p_mkSize, uint32_t p_mkCount )
{
   T_mkSVCObject l_svc;
   T_mkSVCObject* l_result;

   /* Write the system call type in the SVC handler */
   l_svc.type = K_MK_SYSCALL_CREATE_POOL_FUNCTION;
   /* Write the base address of the memory area dedicated to the pool */
   l_svc.data [ K_MK_OFFSET_AREA ] = ( T_mkAddr ) ( p_mkArea );
   /* Write the protection level of the pool */
   l_svc.data [ K_MK_OFFSET_AREA_TYPE ] = ( T_mkAddr ) ( p_mkAreaType );
   /* Write the size of the fixed-size blocks */
   l_svc.data [ K_MK_OFFSET_CHUNK_SIZE ] = ( T_mkAddr ) ( p_mkSize );
   /* Write the number of fixed-size blocks */
   l_svc.data [ K_MK_OFFSET_CHUNK_COUNT ] = ( T_mkAddr ) ( p_mkCount );

   /* Reference the system call in the SVC handler and trigger it */
   l_result = mk_svc_set ( &l_svc );
   _mk_svc_call ( );

   return ( l_result );
}

/**
 * @internal
 * @brief
 * @endinternal
 */

T_mkCode mk_pool_create ( T_mkPoolArea* p_mkArea, T_mkPool** p_mkPool, uint32_t p_mkAreaType, uint32_t p_mkSize, uint32_t p_mkCount )
{
   T_mkCode l_result = K_MK_OK;
   T_mkSVCObject* l_svcPnt;
   uint32_t* l_base = 0, *l_next = 0, l_isr = 0, l_right = 0;

   /* Retrieve the interrupt status */
   l_isr = mk_scheduler_isr ( );

   /* If this function is not executed from an interrupt vector */
   if ( l_isr == K_MK_ISR_NO )
   {
      /* If the input parameters are valid */
      if ( ( p_mkArea != K_MK_NULL ) && ( p_mkPool != K_MK_NULL ) && ( p_mkCount != 0 ) )
      {
         /* Retrieve the execution rights */
         l_right = _mk_scheduler_privileged ( );
         
         /* The pool can be created by a non-privileged task only if it is not protected */
         if ( ( l_right == K_MK_MODE_HANDLER ) || 
            ( ( l_right == K_MK_MODE_THREAD ) && ( ( p_mkAreaType & K_MK_AREA_PROTECTED ) == K_MK_AREA_UNPROTECTED ) ) )
         {
            /* Initialize the variable containing the base address of the pool */
            l_base = ( uint32_t* ) ( p_mkArea->currentAddr );
            
            /* Trigger an SVC request */
            l_svcPnt = mk_pool_call ( p_mkArea, p_mkAreaType, p_mkSize, p_mkCount );

            /* If the pool has been allocated */
            if ( ( l_svcPnt->result == K_MK_OK ) && ( l_svcPnt->handle != K_MK_NULL ) )
            {
               /* Retrieve the pool instance */
               *p_mkPool = l_svcPnt->handle;

               /* Determine the address of the next available block in the memory area */
               p_mkArea->currentAddr = ( uint32_t* ) ( p_mkArea->currentAddr ) + ( p_mkSize * p_mkCount );

               /* Chain the fixed-size blocks */
               /* The chain is built directly in the unallocated memory blocks */
               /* For the number of objects that can be allocated */
               while ( p_mkCount != 0 )
               {
                  /* Write the address of the next element */
                  *l_base = ( uint32_t ) l_next;
                  /* Update the value of the next element */
                  l_next = l_base;
                  /* Move to the next element */
                  l_base = l_base + p_mkSize;
                  /* Decrement the number of objects */
                  p_mkCount--;
               }
            }

            else
            {
               l_result = l_svcPnt->result;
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
      l_result = K_MK_ERROR_ISR;
   }

   return ( l_result );
}