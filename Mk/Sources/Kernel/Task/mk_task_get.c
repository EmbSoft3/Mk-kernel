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
* @file mk_task_get.c
* @brief Definition of the mk_task_get function.
* @date July 8, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkSVCObject* mk_pool_call ( T_mkTask* p_mkTask, uint32_t p_mkOffset )
{
   T_mkSVCObject l_svc;
   T_mkSVCObject* l_result;

   /* Write the system call type in the SVC handler */
   l_svc.type = K_MK_SYSCALL_GET_FUNCTION;
   /* Write the task address */
   l_svc.data [ K_MK_OFFSET_TASK_HANDLE ] = ( T_mkAddr ) p_mkTask;
   /* Configuration of the attribute offset */
   l_svc.data [ K_MK_OFFSET_ARG ] = ( T_mkAddr ) p_mkOffset;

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

T_mkCode mk_task_get ( T_mkTask* p_mkTask, uint32_t* p_mkAttribute, uint32_t p_mkOffset )
{
   T_mkCode l_result = K_MK_OK;
   T_mkSVCObject* l_svcPnt;

   /* Retrieve the interrupt status  */
   uint32_t l_isr = mk_scheduler_isr ( );

   /* If the input parameters are valid */
   if ( ( p_mkTask != K_MK_NULL ) && ( p_mkAttribute != K_MK_NULL ) && ( p_mkOffset <= K_MK_CURRENT_PRIORITY ) )
   {
      /* If this function is not executed from an interrupt vector */
      if ( l_isr == K_MK_ISR_NO )
      {
         /* Trigger an SVC request */
         l_svcPnt = mk_pool_call ( p_mkTask, p_mkOffset );
         *p_mkAttribute = ( uint32_t ) l_svcPnt->handle;
         l_result = l_svcPnt->result;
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