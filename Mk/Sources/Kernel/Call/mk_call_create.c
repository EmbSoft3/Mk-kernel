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
* @file mk_call_create.c
* @brief Definition of the mk_call_create function.
* @date August 29, 2020
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_create ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   /* If a new task must be created */
   if ( p_mkObject->type == K_MK_SYSCALL_CREATE_TASK_FUNCTION )
   {
      mk_call_createTask ( p_mkObject, p_mkStatus );
   }

   /* Else if a new allocation manager must be created */
   else if ( p_mkObject->type == K_MK_SYSCALL_CREATE_POOL_FUNCTION )
   {
      mk_call_createPool ( p_mkObject );
   }

   /* Else if a new message box must be created */
   else if ( p_mkObject->type == K_MK_SYSCALL_CREATE_MAIL_FUNCTION )
   {
      mk_call_createMail ( p_mkObject );
   }

   /* Else if a new event field must be created */
   else if ( p_mkObject->type == K_MK_SYSCALL_CREATE_EVENT_FUNCTION )
   {
      mk_call_createEvent ( p_mkObject );
   }

   /* Else if a new mutex must be created */
   else if ( p_mkObject->type == K_MK_SYSCALL_CREATE_MUTEX_FUNCTION )
   {
      mk_call_createMutex ( p_mkObject );
   }

   /* Else if a new semaphore must be created */
   else if ( p_mkObject->type == K_MK_SYSCALL_CREATE_SEMAPHORE_FUNCTION )
   {
      mk_call_createSemaphore ( p_mkObject );
   }

   /* Else if a new callback function must be created */
   else if ( p_mkObject->type == K_MK_SYSCALL_CREATE_CALLBACK_FUNCTION )
   {
      mk_call_createCallbackFunction ( p_mkObject );
   }

   /* Else if a new callback handler must be created */
   else if ( p_mkObject->type == K_MK_SYSCALL_CREATE_CALLBACK_HANDLER_FUNCTION )
   {
      mk_call_createCallbackHandler ( p_mkObject );
   }

   else
   {
      /* Do nothing */
   }

   return;
}