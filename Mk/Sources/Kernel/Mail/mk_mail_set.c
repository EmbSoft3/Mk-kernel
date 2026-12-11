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
* @file mk_mail_set.c
* @brief Definition of the mk_mail_set function.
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

uint32_t mk_mail_set ( T_mkTask* p_mkTask, T_mkMailSynchro* p_mkPoster, T_mkMail* p_mkMail, T_mkAddr p_mkMessage, uint32_t p_mkStatus )
{
   uint32_t l_result = K_MK_SYNC_KO;
   uint32_t l_right, l_area = K_MK_AREA_UNPROTECTED;

   /* This parameter is present for the compatibility of the */
   /* synchronization functions */
   ( void ) p_mkPoster;

   /* Retrieve the execution level of the processor */
   l_right = _mk_scheduler_privileged ( );

   /* If the message box is protected, the type of the memory area must be retrieved */
   if ( ( p_mkMail->poster.type & K_MK_AREA_PROTECTED ) == K_MK_AREA_PROTECTED )
   {
      /* Retrieve the privilege level of the memory area of the message box */
      l_area |= _mk_memory_isPrivilegedArea ( ( uint8_t* ) p_mkMail->msgAddr );
      l_area |= _mk_memory_isPrivilegedArea ( ( uint8_t* ) p_mkMail->msgAddr + ( p_mkMail->msgNumber * ( p_mkMail->msgSize << 2 ) ) - 1 );
   }

   else
   {
      /* Do nothing */
      /* If the box is not protected, a non-privileged task can post in it regardless of the type */
      /* of memory of the box */
   }
  
   /* The user buffer is also tested so that a non-privileged task does not read privileged memory */
   l_area |= _mk_memory_isPrivilegedArea ( ( uint8_t* ) p_mkMessage );
   l_area |= _mk_memory_isPrivilegedArea ( ( uint8_t* ) p_mkMessage + ( p_mkMail->msgSize << 2 ) - 1 );

   /* The message copy must not be performed when the conditions below are met: */
   /* - the system call was not made from an interrupt vector. */
   /* - the execution level of the processor is 'Thread' mode. */
   /* - the copy has not been performed exclusively in the non-privileged area. */

   if ( ( p_mkStatus == K_MK_ISR_NO ) && ( l_right == K_MK_MODE_THREAD ) && ( l_area != K_MK_AREA_UNPROTECTED ) )
   {
      /* Trigger the routine handling the rights errors */
      mk_handler_rightFault ( );

      l_result = K_MK_SYNC_RIGHT;
   }

   else
   {
      /* If at least one element of the message box is available */
      if ( p_mkMail->unused.item != K_MK_NULL )
      {
         /* Copy the address of the current task into the message box */
         p_mkMail->unused.item->task = p_mkTask;
         /* Copy the user message into the new item */
         _copy ( p_mkMail->unused.item->pnt, p_mkMessage, p_mkMail->msgSize << 2 );

         /* If an item is already present in the list */
         if ( p_mkMail->poster.item != K_MK_NULL )
         {
            /* Configure the "next" pointer of the item already present */
            p_mkMail->poster.item->next = p_mkMail->unused.item;
         }

         else
         {
            /* No item was present in the message box */
            /* Configure the read pointer */
            p_mkMail->pender.item = p_mkMail->unused.item;
         }

         /* Add the new item at the end of the list */
         p_mkMail->poster.item = p_mkMail->unused.item;
         /* Update the pointer of the list containing the unused items */
         p_mkMail->unused.item = p_mkMail->unused.item->next;
         /* The new message is added at the end of the list */
         p_mkMail->poster.item->next = K_MK_NULL;
         /* Update the synchronization object */
         mk_mail_setSynchro ( p_mkTask, p_mkMail );

         l_result = K_MK_SYNC_OK;
      }

      else
      {
         /* Update the synchronization object */
         mk_mail_clearSynchro ( p_mkTask, p_mkMessage );
      }
   }

   return ( l_result );
}