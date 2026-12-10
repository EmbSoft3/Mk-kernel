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
* @file mk_event_clear.c
* @brief Definition of the mk_event_clear function.
* @date June 24, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkCode mk_event_call ( T_mkEvent* p_mkEvent, uint32_t p_mkFlag )
{
   T_mkSVCObject l_svc;
   T_mkSVCObject* l_svcPnt;

   /* Write the system call type in the SVC handler */
   l_svc.type = K_MK_SYSCALL_SYNCHRO_EVENT_CLEAR_FUNCTION;
   /* Write the event field instance in the SVC handler */
   l_svc.data [ K_MK_OFFSET_SYNC_HANDLE ] = ( T_mkAddr ) ( p_mkEvent );
   /* Write the events to be reset */
   l_svc.data [ K_MK_OFFSET_PARAM_OBJECT ] = ( T_mkAddr ) ( p_mkFlag );

   /* Reference the system call in the SVC handler and trigger it */
   l_svcPnt = mk_svc_set ( &l_svc );
   _mk_svc_call ( );

   return ( l_svcPnt->result );
}

/**
 * @internal
 * @brief
 * @endinternal
 */

T_mkCode mk_event_clear ( T_mkEvent* p_mkEvent, uint32_t p_mkFlag )
{
   T_mkCode l_result = K_MK_OK;
   uint32_t l_mask, l_isr, l_right;

   /* If the parameter is valid */
   if ( p_mkEvent != K_MK_NULL )
   {
      /* If flags can be reset */
      if ( ( p_mkFlag & ( ~K_MK_EVENT_MASK ) ) != 0 )
      {
         /* Retrieve the interrupt status */
         l_isr = mk_scheduler_isr ( );
         /* Retrieve the execution rights */
         l_right = _mk_scheduler_privileged ( );

         /* If the task has sufficient rights to perform the system call */
         if ( ( l_isr != K_MK_ISR_NO ) || ( l_right == K_MK_MODE_HANDLER ) || ( ( l_right == K_MK_MODE_THREAD ) &&
            ( ( p_mkEvent->type & K_MK_AREA_PROTECTED ) == K_MK_AREA_UNPROTECTED ) ) )
         {
            /* Enter the critical section */
            /* The mask value must be retrieved because this function can be */
            /* executed in an interrupt vector. */
            /* This function has no effect when executed in Thread mode. */
            l_mask = _mk_scheduler_maskFromIsr ( K_MK_SCHEDULER_MASK_PRIORITY );

            /* Trigger an SVC request */
            l_result = mk_event_call ( p_mkEvent, p_mkFlag );

            /* Exit the critical section */
            /* This function has no effect when executed in Thread mode. */
            _mk_scheduler_unmaskFromIsr ( l_mask );
         }

         else
         {
            l_result = K_MK_ERROR_RIGHT;
         }
      }

      else
      {
         /* Do nothing */
      }
   }

   else
   {
      l_result = K_MK_ERROR_PARAM;
   }

   return ( l_result );
}
