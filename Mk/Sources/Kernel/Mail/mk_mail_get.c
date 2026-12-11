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
* @file mk_mail_get.c
* @brief Definition of the mk_mail_get function.
* @date June 10, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_mail_setSynchro ( T_mkTask* p_mkTask, T_mkMail* p_mkMail )
{
   /* If the system call has not been triggered from an interrupt vector */
   if ( p_mkTask != K_MK_NULL )
   {
      /* Update the synchronization pointer */
      /* This pointer is used to verify the result of the system call */
      p_mkTask->synchro.object = ( T_mkAddr ) p_mkMail;
   }

   else
   {
      /* Do nothing */
   }

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_mail_clearSynchro ( T_mkTask* p_mkTask, T_mkAddr p_mkMessage )
{
   /* If the system call has not been triggered from an interrupt vector */
   if ( p_mkTask != K_MK_NULL )
   {
      /* Save the address of the message */
      p_mkTask->synchro.message = p_mkMessage;

      /* Update the synchronization pointer */
      /* This pointer is used to verify the result of the system call */
      p_mkTask->synchro.object = K_MK_NULL;
   }

   else
   {
      /* Do nothing */
   }

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_mail_setTaskAddr ( T_mkTask* p_mkTask, T_mkMail* p_mkMail )
{
   T_mkSVCObject* l_svc = ( T_mkSVCObject* ) p_mkTask->svc;

   /* Save the address of the task that posted the message */
   /* in the SVC handler */
   l_svc->handle = ( T_mkAddr ) ( p_mkMail->pender.item->task );

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

uint32_t mk_mail_get ( T_mkTask* p_mkTask, T_mkMailSynchro* p_mkPender, T_mkMail* p_mkMail, T_mkAddr p_mkMessage, uint32_t p_mkStatus )
{
   uint32_t l_result = K_MK_SYNC_KO;
   T_mkMailItem* l_item;
   uint32_t l_area;

   /* This parameter is present for the compatibility of the */
   /* synchronization functions */
   ( void ) p_mkPender;

   /* Retrieve the privilege level of the memory area */
   l_area  = _mk_memory_isPrivilegedArea ( ( uint8_t* ) p_mkMessage );
   l_area |= _mk_memory_isPrivilegedArea ( ( uint8_t* ) p_mkMessage + ( p_mkMail->msgSize << 2 ) - 1 );

   /* The message copy must not be performed when the 3 conditions below are met: */
   /* - the system call was not made from an interrupt vector. */
   /* - the message copy is not exclusively in the non-privileged area. */
   /* - the task that made the system call is not privileged. */

   if ( ( p_mkStatus == K_MK_ISR_NO ) && ( l_area != K_MK_AREA_UNPROTECTED ) &&
         ( ( p_mkTask->attribute.type & K_MK_TYPE_PRIVILEGED ) == K_MK_TYPE_DEFAULT ) )
   {
      /* Trigger the routine handling the rights errors */
      mk_handler_rightFault ( );

      l_result = K_MK_SYNC_RIGHT;
   }

   else
   {
      /* If at least one element of the message box is available */
      if ( p_mkMail->pender.item != K_MK_NULL )
      {
         /* Save the address of the element to provide */
         l_item = p_mkMail->pender.item;
         /* Copy the message into the memory provided by the user */
         _copy ( p_mkMessage, l_item->pnt, p_mkMail->msgSize << 2 );
         /* Save the address of the task that posted the message */
         mk_mail_setTaskAddr ( p_mkTask, p_mkMail );

         /* If all the posted messages have been retrieved */
         if ( p_mkMail->pender.item->next == K_MK_NULL )
         {
            /* Update the list pointer */
            p_mkMail->poster.item = K_MK_NULL;
         }

         else
         {
            /* Do nothing */
         }

         /* Update the pointer of the list containing the unread elements */
         p_mkMail->pender.item = l_item->next;
         /* Add the item to the list of unused items */
         l_item->next = p_mkMail->unused.item;
         /* Update the pointer of the list containing the */
         /* unused items */
         p_mkMail->unused.item = l_item;
         /* Update the synchronization object */
         mk_mail_setSynchro ( p_mkTask, p_mkMail );

         l_result = K_MK_SYNC_OK;
      }

      else
      {
         /* Update the synchronization pointer */
         mk_mail_clearSynchro ( p_mkTask, p_mkMessage );
      }
   }

   return ( l_result );
}