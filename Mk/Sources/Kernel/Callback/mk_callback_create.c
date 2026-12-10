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
* @file mk_callback_create.c
* @brief Definition of the mk_callback_create function.
* @date September 7, 2020
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkSVCObject* mk_callback_call ( T_mkCallbackHandler* p_mkHandler, T_mkAddr p_mkFunction, uint32_t p_mkAreaType )
{
   T_mkSVCObject l_svc;
   T_mkSVCObject* l_result;

   /* Write the system call type in the SVC handler */
   l_svc.type = K_MK_SYSCALL_CREATE_CALLBACK_FUNCTION;
   /* Write the protection level of the callback function */
   l_svc.data [ K_MK_OFFSET_AREA_TYPE ] = ( T_mkAddr ) ( p_mkAreaType );
   /* Write the callback handler instance */
   l_svc.data [ K_MK_OFFSET_SYNC_HANDLE ] = ( T_mkAddr ) ( p_mkHandler );
   /* Write the address of the callback function */
   l_svc.data [ K_MK_OFFSET_FUNCTION ] = ( T_mkAddr ) ( p_mkFunction );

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


T_mkCode mk_callback_create ( T_mkCallbackHandler* p_mkHandler, uint32_t p_mkAreaType, T_mkCallback** p_mkCallback, T_mkAddr p_mkFunction )
{
   T_mkCode l_result = K_MK_OK;
   T_mkSVCObject* l_svcPnt;
   uint32_t l_isr = 0, l_right = 0;

   /* Retrieve the interrupt status */
   l_isr = mk_scheduler_isr ( );

   /* If this function is not executed from an interrupt vector */
   if ( l_isr == K_MK_ISR_NO )
   {
      /* If the parameters are valid */
      if ( ( p_mkHandler != K_MK_NULL ) && ( p_mkCallback != K_MK_NULL ) && ( p_mkFunction != K_MK_NULL ) )
      {
         /* Retrieve the execution rights */
         l_right = _mk_scheduler_privileged ( );
         
         /* If the task has sufficient rights to perform the system call */
         if ( ( l_right == K_MK_MODE_HANDLER ) || 
            ( ( l_right == K_MK_MODE_THREAD ) && ( ( p_mkAreaType & K_MK_AREA_PROTECTED ) == K_MK_AREA_UNPROTECTED ) ) )
         {
            /* Trigger an SVC request */
            l_svcPnt = mk_callback_call ( p_mkHandler, p_mkFunction, p_mkAreaType );

            /* If the system call completed successfully */
            if ( ( l_svcPnt->result == K_MK_OK ) && ( l_svcPnt->handle != K_MK_NULL ) )
            {
               /* Retrieve the address of the callback function */
               *p_mkCallback = l_svcPnt->handle;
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