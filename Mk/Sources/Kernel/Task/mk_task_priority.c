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
* @file mk_task_priority.c
* @brief Definition of the mk_task_priority function.
* @date July 6, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkSVCObject* mk_task_call ( T_mkTask* p_mkTask, uint32_t p_mkPriority )
{
   T_mkSVCObject l_svc;
   T_mkSVCObject* l_result;

   /* Write the system call type in the SVC handler */
   l_svc.type = K_MK_SYSCALL_PRIORITY_FUNCTION;
   /* Write the address of the task whose priority must be modified */
   l_svc.data [ K_MK_OFFSET_TASK_HANDLE ] = ( T_mkAddr ) ( p_mkTask );
   /* Write the new priority */
   l_svc.data [ K_MK_OFFSET_PRIORITY ] = ( T_mkAddr ) ( p_mkPriority );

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

T_mkCode mk_task_priority ( T_mkTask* p_mkTask, uint32_t p_mkPriority )
{
   T_mkCode l_result = K_MK_OK;
   uint32_t l_mask, l_isr, l_right;
   T_mkSVCObject* l_svcPnt;

   /* If the parameter is null */
   if ( p_mkTask == K_MK_NULL )
   {
      /* The task whose priority must be modified is the current task */
      p_mkTask = g_mkScheduler.currentTask;
   }

   else
   {
      /* Do nothing */
   }

   /* If the input parameters are valid */
   if ( ( p_mkPriority > 0 ) && ( p_mkPriority <= K_MK_SCHEDULER_PRIORITY_NUMBER ) )
   {
      /* Retrieve the interrupt status */
      l_isr = mk_scheduler_isr ( );

      /* Retrieve the execution rights */
      l_right = _mk_scheduler_privileged ( );

      /* If the task has sufficient rights to perform the system call */
      if ( ( l_isr != K_MK_ISR_NO ) || ( l_right == K_MK_MODE_HANDLER ) || ( ( l_right == K_MK_MODE_THREAD ) &&
         ( ( p_mkTask->attribute.type & K_MK_TYPE_PRIVILEGED ) == K_MK_TYPE_DEFAULT ) ) )
      {
         /* Enter the critical section */
         /* The mask value must be retrieved because this function can be */
         /* executed in an interrupt vector. */
         /* This function has no effect when executed in Thread mode. */
         l_mask = _mk_scheduler_maskFromIsr ( K_MK_SCHEDULER_MASK_PRIORITY );

         /* Trigger an SVC request */
         l_svcPnt = mk_task_call ( p_mkTask, p_mkPriority );

         /* Exit the critical section */
         /* This function has no effect when executed in Thread mode. */
         _mk_scheduler_unmaskFromIsr ( l_mask );

         l_result = l_svcPnt->result;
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