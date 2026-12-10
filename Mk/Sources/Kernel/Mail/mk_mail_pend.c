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
* @file mk_mail_pend.c
* @brief Definition of the mk_mail_pend function.
* @date May 12, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkSVCObject* mk_mail_call ( T_mkMail* p_mkMail, T_mkAddr p_mkMessage, uint32_t p_mkTick )
{
   T_mkSVCObject l_svc;
   T_mkSVCObject* l_result;

   /* Write the system call type in the SVC handler */
   l_svc.type = K_MK_SYSCALL_SYNCHRO_MAILBOX_PEND_FUNCTION;
   /* Write the duration of the delay */
   l_svc.data [ K_MK_OFFSET_TICK ] = ( T_mkAddr ) ( p_mkTick );
   /* Write the timeout deadline */
   l_svc.data [ K_MK_OFFSET_TIMEOUT ] = ( T_mkAddr ) ( 0 );
   /* Write the address of the message box */
   l_svc.data [ K_MK_OFFSET_PARAM_OBJECT ] = ( T_mkAddr ) ( p_mkMail );
   /* Write the address of the message to retrieve */
   l_svc.data [ K_MK_OFFSET_MESSAGE ] = ( T_mkAddr ) ( p_mkMessage );
   /* Write the state of the task following the system call */
   l_svc.data [ K_MK_OFFSET_NEXT_STATE ] = ( T_mkAddr ) K_MK_STATE_READY;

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

T_mkCode mk_mail_pend ( T_mkTask** p_mkTask, T_mkMail* p_mkMail, T_mkAddr p_mkMessage, uint32_t p_mkTick )
{
   T_mkCode l_result = K_MK_OK;
   T_mkSVCObject* l_svcPnt;
   uint32_t l_isr, l_right, l_area;
   
   /* If the input parameters are valid */
   if ( ( p_mkMail != K_MK_NULL ) && ( p_mkMessage != K_MK_NULL ) )
   {
      /* Retrieve the interrupt status */
      l_isr = mk_scheduler_isr ( );

      /* If this function is not executed from an interrupt vector */
      if ( l_isr == K_MK_ISR_NO )
      {
         /* Retrieve the execution rights */
         l_right = _mk_scheduler_privileged ( );

         /* Retrieve the privilege level of the memory area */
         l_area  = _mk_memory_isPrivilegedArea ( ( uint8_t* ) p_mkMessage );
         l_area |= _mk_memory_isPrivilegedArea ( ( uint8_t* ) p_mkMessage + ( p_mkMail->msgSize << 2 ) - 1 );

         /* If the task has sufficient rights to perform the system call */
         if ( ( l_right == K_MK_MODE_HANDLER ) || ( ( l_right == K_MK_MODE_THREAD ) &&
            ( ( p_mkMail->poster.type & K_MK_AREA_PROTECTED ) == K_MK_AREA_UNPROTECTED ) && ( l_area == K_MK_AREA_UNPROTECTED ) ) )
         {
            /* Trigger an SVC request */
            l_svcPnt = mk_mail_call ( p_mkMail, p_mkMessage, p_mkTick );

            /* When the task wakes up, three situations can occur: */
            /* - the task has retrieved a message, the "object" attribute points to the message box. */
            /* - the task has not retrieved a message, the "object" attribute is null */
            /* - the box has been deleted, the "object" attribute is invalid */

            /* If the system call completed successfully */
            if ( l_svcPnt->result == K_MK_OK )
            {
               /* If the message has not been retrieved and the function is not executed in an interrupt vector */
               if ( g_mkScheduler.currentTask->synchro.object == K_MK_NULL )
               {
                  l_result = K_MK_ERROR_TIMEOUT;
               }

               /* Else if the message box has been deleted while the task was blocked */
               else if ( g_mkScheduler.currentTask->synchro.object == K_MK_INVALID_HANDLE )
               {
                  l_result = K_MK_ERROR_UNEXPECTED;
               }

               else
               {
                  /* If the task address must be retrieved */
                  if ( p_mkTask != K_MK_NULL )
                  {
                     /* Retrieve the task address */
                     *p_mkTask = l_svcPnt->handle;
                  }

                  else
                  {
                     /* Do nothing */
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