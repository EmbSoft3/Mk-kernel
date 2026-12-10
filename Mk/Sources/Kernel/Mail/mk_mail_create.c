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
* @file mk_mail_create.c
* @brief Definition of the mk_mail_create function.
* @date May 12, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkSVCObject* mk_mail_call ( T_mkPoolArea* p_mkMsgArea, uint32_t p_mkAreaType, uint32_t p_mkMsgSize, uint32_t p_mkMsgNumber )
{
   T_mkSVCObject l_svc;
   T_mkSVCObject* l_result;

   /* Write the system call type in the SVC handler */
   l_svc.type = K_MK_SYSCALL_CREATE_MAIL_FUNCTION;
   /* Write the address of the memory manager */
   l_svc.data [ K_MK_OFFSET_AREA ] = ( T_mkAddr ) ( p_mkMsgArea );
   /* Write the protection level of the message box */
   l_svc.data [ K_MK_OFFSET_AREA_TYPE ] = ( T_mkAddr ) ( p_mkAreaType );
   /* Write the size of the messages of the box */
   l_svc.data [ K_MK_OFFSET_CHUNK_SIZE ] = ( T_mkAddr ) ( p_mkMsgSize );
   /* Write the number of messages of the box */
   l_svc.data [ K_MK_OFFSET_CHUNK_COUNT ] = ( T_mkAddr ) ( p_mkMsgNumber );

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

T_mkCode mk_mail_create ( T_mkMail** p_mkMail, uint32_t p_mkAreaType, T_mkPoolArea* p_mkMsgArea, uint32_t p_mkMsgSize, uint32_t p_mkMsgNumber )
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
      if ( ( p_mkMail != K_MK_NULL ) && ( p_mkMsgArea != K_MK_NULL ) &&
           ( p_mkMsgSize != 0 ) && ( p_mkMsgNumber != 0 ) )
      {
         /* Retrieve the execution rights */
         l_right = _mk_scheduler_privileged ( );
         
         /* The box can be created by a non-privileged task only if it is not protected */
         if ( ( l_right == K_MK_MODE_HANDLER ) || 
            ( ( l_right == K_MK_MODE_THREAD ) && ( ( p_mkAreaType & K_MK_AREA_PROTECTED ) == K_MK_AREA_UNPROTECTED ) ) )
         {
            /* Trigger an SVC request */
            l_svcPnt = mk_mail_call ( p_mkMsgArea, p_mkAreaType, p_mkMsgSize, p_mkMsgNumber );

            /* If a message box has been allocated */
            if ( ( l_svcPnt->result == K_MK_OK ) && ( l_svcPnt->handle != K_MK_NULL ) )
            {
               /* Retrieve the address of the message box */
               *p_mkMail = l_svcPnt->handle;

               /* Update the pointer of the memory manager */
               p_mkMsgArea->currentAddr = ( uint32_t* ) ( ( uint32_t* ) p_mkMsgArea->currentAddr ) +
                                          ( p_mkMsgSize * p_mkMsgNumber );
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