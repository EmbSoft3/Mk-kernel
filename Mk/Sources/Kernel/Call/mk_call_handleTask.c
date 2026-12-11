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
* @file mk_call_handleTask.c
* @brief Definition of the mk_call_handleTask function.
* @date August 29, 2020
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_handleTask ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   /* If a context switch must be performed */
   if ( p_mkObject->type == K_MK_SYSCALL_YIELD_FUNCTION )
   {
      mk_call_yield ( p_mkObject, p_mkStatus );
   }

   /* Else if a task must be delayed */
   else if ( p_mkObject->type == K_MK_SYSCALL_SLEEP_FUNCTION )
   {
      mk_call_sleep ( p_mkObject, p_mkStatus );
   }

   /* Else if an attribute of a task must be returned */
   else if ( p_mkObject->type == K_MK_SYSCALL_GET_FUNCTION )
   {
      mk_call_getTaskAttribute ( p_mkObject );
   }

   /* Else if the CPU load of a task must be returned */
   else if ( p_mkObject->type == K_MK_SYSCALL_GET_LOAD_FUNCTION )
   {
      mk_call_getTaskLoad ( p_mkObject );
   }

   /* Else if the instance of a task must be returned */
   else if ( p_mkObject->type == K_MK_SYSCALL_GET_HANDLE_FUNCTION )
   {
      mk_call_getTaskHandle ( p_mkObject );
   }

   /* Else if a task must be resumed */
   else if ( p_mkObject->type == K_MK_SYSCALL_RESUME_FUNCTION )
   {
      mk_call_resume ( p_mkObject, p_mkStatus );
   }

   /* Else if a task must be suspended */
   else if ( p_mkObject->type == K_MK_SYSCALL_SUSPEND_FUNCTION )
   {
      mk_call_suspend ( p_mkObject, p_mkStatus );
   }

   /* Else if a task must be delayed */
   else if ( p_mkObject->type == K_MK_SYSCALL_DELAY_FUNCTION )
   {
      mk_call_delay ( p_mkObject, p_mkStatus );
   }

   /* Else if the priority of a task must be modified */
   else if ( p_mkObject->type == K_MK_SYSCALL_PRIORITY_FUNCTION )
   {
      mk_call_priority ( p_mkObject, p_mkStatus );
   }

   /* Else if a task must be terminated */
   else if ( p_mkObject->type == K_MK_SYSCALL_TERMINATE_FUNCTION )
   {
      mk_call_terminate ( p_mkObject, p_mkStatus );
   }

   else
   {
      /* Do nothing */
   }

   return;
}