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
* @file mk_mutex_take.c
* @brief Definition of the mk_mutex_take function.
* @date March 26, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkCode mk_mutex_call ( T_mkMutex* p_mkMutex, uint32_t p_mkTick )
{
   T_mkSVCObject l_svc;
   T_mkSVCObject* l_svcPnt;

   /* Write the system call type in the SVC handler */
   l_svc.type = K_MK_SYSCALL_SYNCHRO_MUTEX_TAKE_FUNCTION;
   /* Write the mutex instance */
   l_svc.data [ K_MK_OFFSET_SYNC_HANDLE ] = ( T_mkAddr ) ( p_mkMutex );
   /* Write the duration of the delay */
   l_svc.data [ K_MK_OFFSET_TICK ] = ( T_mkAddr ) ( p_mkTick );
   /* Write the timeout deadline */
   l_svc.data [ K_MK_OFFSET_TIMEOUT ] = ( T_mkAddr ) ( 0 );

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

T_mkCode mk_mutex_take ( T_mkMutex* p_mkMutex, uint32_t p_mkTick )
{
   T_mkCode l_result = K_MK_OK;
   uint32_t l_isr, l_right;

   /* If the parameter is valid */
   if ( p_mkMutex != K_MK_NULL )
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
            ( ( p_mkMutex->type & K_MK_AREA_PROTECTED ) == K_MK_AREA_UNPROTECTED ) ) )
         {
            /* If the task does not already own a mutex (simplification of the priority inheritance mechanism) */
            if ( g_mkScheduler.currentTask->synchro.mutex == K_MK_NULL )
            {
               /* Trigger an SVC request */
               l_result = mk_mutex_call ( p_mkMutex, p_mkTick );

               /*  When the task wakes up, two situations can occur: */
               /*  - the task has obtained the mutex, the "owner" attribute of the mutex points to the current task */
               /*  - the task has not obtained the mutex, the "owner" attribute of the mutex does not point to the current task, */
               /*    the object pointer is null */

               /* If no error occurred during the system call */
               if ( l_result == K_MK_OK )
               {
                  /* If the mutex is not locked (delay expired) */
                  if ( g_mkScheduler.currentTask->synchro.object == K_MK_NULL )
                  {
                     l_result = K_MK_ERROR_TIMEOUT;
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

            /* The task already owns a mutex */
            else
            {
               l_result = K_MK_ERROR_NESTED;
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