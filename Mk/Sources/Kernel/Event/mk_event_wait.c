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
* @file mk_event_wait.c
* @brief Definition of the mk_event_wait function.
* @date June 24, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkSVCObject* mk_event_call ( T_mkEvent* p_mkEvent, uint32_t p_mkFlag, uint32_t p_mkTick )
{
   T_mkSVCObject l_svc;
   T_mkSVCObject* l_result;

   /* Write the system call type in the SVC handler */
   l_svc.type = K_MK_SYSCALL_SYNCHRO_EVENT_WAIT_FUNCTION;
   /* Write the event field instance */
   l_svc.data [ K_MK_OFFSET_SYNC_HANDLE ] = ( T_mkAddr ) ( p_mkEvent );
   /* Write the timeout duration */
   l_svc.data [ K_MK_OFFSET_TICK ] = ( T_mkAddr ) ( p_mkTick );
   /* Write the timeout expiration */
   l_svc.data [ K_MK_OFFSET_TIMEOUT ] = ( T_mkAddr ) ( 0 );
   /* Write the events to be reset */
   l_svc.data [ K_MK_OFFSET_PARAM_OBJECT ] = ( T_mkAddr ) ( p_mkFlag );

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

T_mkCode mk_event_wait ( T_mkEvent* p_mkEvent, uint32_t p_mkInFlag, uint32_t* p_mkOutFlag, uint32_t p_mkTick )
{
   T_mkCode l_result = K_MK_OK;
   T_mkSVCObject* l_svcPnt;
   uint32_t l_isr, l_right;
   
   /* If parameters are valid and if the wait flag is non-zero (immediate return AND or infinite wait OR) */
   if ( ( p_mkEvent != K_MK_NULL ) && ( p_mkOutFlag != K_MK_NULL ) &&
      ( ( p_mkInFlag & ( ~K_MK_EVENT_MASK ) ) != 0 ) )
   {
      /* Retrieve the interrupt status */
      l_isr = mk_scheduler_isr ( );

      /* If this function is not executed from an interrupt vector */
      if ( l_isr == K_MK_ISR_NO )
      {
         /* Retrieve the execution rights */
         l_right = _mk_scheduler_privileged ( );

         /* If the task has sufficient rights to perform the system call */
         if ( ( l_right == K_MK_MODE_HANDLER ) || ( ( l_right == K_MK_MODE_THREAD ) &&
            ( ( p_mkEvent->type & K_MK_AREA_PROTECTED ) == K_MK_AREA_UNPROTECTED ) ) )
         {
            /* Reset the result */
            *p_mkOutFlag = 0;

            /* Trigger an SVC request */
            l_svcPnt = mk_event_call ( p_mkEvent, p_mkInFlag, p_mkTick );

            /* When the task wakes up, three situations can occur: */
            /* - one or more events have been set, the "object" attribute of the task points to the event field. */
            /* - one or more events have not been set, the "object" attribute of the task is null. */
            /* - the event field has been deleted, the "object" attribute of the task is invalid. */

            /* If the system call succeeded */
            if ( l_svcPnt->result == K_MK_OK )
            {
               /* If the events were not set */
               if ( g_mkScheduler.currentTask->synchro.object == K_MK_NULL )
               {
                  l_result = K_MK_ERROR_TIMEOUT;
               }

               /* Else if the event field was deleted while the task was blocked */
               else if ( g_mkScheduler.currentTask->synchro.object == K_MK_INVALID_HANDLE )
               {
                  l_result = K_MK_ERROR_UNEXPECTED;
               }

               else
               {
                  /* Retrieve the result */
                  *p_mkOutFlag = g_mkScheduler.currentTask->synchro.event & ( ~K_MK_EVENT_MASK );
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