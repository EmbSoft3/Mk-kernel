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
* @file mk_pool_allocSafe.c
* @brief Definition of the mk_pool_allocSafe function.
* @date July 15, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkSVCObject* mk_pool_call ( T_mkPool* p_mkPool, uint32_t p_mkTick )
{
   T_mkSVCObject l_svc;
   T_mkSVCObject* l_result;

   /* Write the system call type in the SVC handler */
   l_svc.type = K_MK_SYSCALL_SYNCHRO_POOL_ALLOC_FUNCTION;
   /* Write the pool instance */
   l_svc.data [ K_MK_OFFSET_SYNC_HANDLE ] = ( T_mkAddr ) ( p_mkPool );
   /* Write the duration of the delay */
   l_svc.data [ K_MK_OFFSET_TICK ] = ( T_mkAddr ) ( p_mkTick );
   /* Write the timeout deadline */
   l_svc.data [ K_MK_OFFSET_TIMEOUT ] = ( T_mkAddr ) ( 0 );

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

T_mkCode mk_pool_allocSafe ( T_mkPool* p_mkPool, T_mkAddr* p_mkAddr, uint32_t p_mkClear, uint32_t p_mkTick )
{
   T_mkCode l_result = K_MK_OK;
   T_mkSVCObject* l_svcPnt;
   uint32_t l_counter, l_isr, l_right;
   uint32_t* l_addr = K_MK_NULL;

   /* If the parameters are valid */
   if ( ( p_mkPool != K_MK_NULL ) && ( p_mkAddr != K_MK_NULL ) )
   {
      /* Reset the return variable */
      *p_mkAddr = K_MK_NULL;
      
      /* Retrieve the interrupt status */
      l_isr = mk_scheduler_isr ( );

      /* If this function is not executed from an interrupt vector */
      if ( l_isr == K_MK_ISR_NO )
      {
         /* Retrieve the execution rights */
         l_right = _mk_scheduler_privileged ( );

         /* If the task has sufficient rights to perform the system call */
         if ( ( l_right == K_MK_MODE_HANDLER ) || ( ( l_right == K_MK_MODE_THREAD ) &&
            ( ( p_mkPool->type & K_MK_AREA_PROTECTED ) == K_MK_AREA_UNPROTECTED ) ) )
         {
            /* Trigger an SVC request */
            l_svcPnt = mk_pool_call ( p_mkPool, p_mkTick );

            /* When the task wakes up, three situations can occur: */
            /* - the task has obtained a memory block, the "handle" pointer is not null. */
            /* - the task has not obtained a memory block, the "handle" pointer is null */
            /* - the pool has been deleted, the "object" attribute of the task is invalid */

            /* If the system call completed successfully */
            if ( l_svcPnt->result == K_MK_OK )
            {
               /* If the pool has been deleted while the task was blocked */
               if ( g_mkScheduler.currentTask->synchro.object == K_MK_INVALID_HANDLE )
               {
                  l_result = K_MK_ERROR_UNEXPECTED;
               }

               else
               {
                  /* If the dynamic allocation has failed */
                  if ( ( g_mkScheduler.currentTask->synchro.object == K_MK_NULL ) || ( l_svcPnt->handle == K_MK_NULL ) )
                  {
                     l_result = K_MK_ERROR_MALLOC;
                  }

                  else
                  {
                     /* Retrieve the instance of the allocated memory block */
                     l_addr = ( uint32_t* ) l_svcPnt->handle;

                     /* Reset the allocated memory chunk */
                     for ( l_counter = 0 ; ( l_counter < p_mkPool->size ) &&  ( p_mkClear == K_MK_POOL_CLEAR ) ; l_counter++ )
                     {
                        /* Clear the current word */
                        *( l_addr + l_counter ) = 0;
                     }

                     /* Update the result */
                     *p_mkAddr = l_addr;
                  }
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
         l_result = K_MK_ERROR_ISR;
      }
   }

   else
   {
      l_result = K_MK_ERROR_PARAM;
   }

   return ( l_result );
}