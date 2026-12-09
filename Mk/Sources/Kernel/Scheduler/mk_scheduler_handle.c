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
* @file mk_scheduler_handle.c
* @brief Definition of the mk_scheduler_handle function.
* @date March 17, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_scheduler_handleSVC ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   /* If the system call is of type 'TASK' */
   if ( ( p_mkObject->type >= K_MK_SYSCALL_TASK_FIRST_ID ) && ( p_mkObject->type <= K_MK_SYSCALL_TASK_LAST_ID ) )
   {
      mk_call_handleTask ( p_mkObject, p_mkStatus );
   }

   /* Else if the system call is of type 'SYNCHRO' */
   else if ( ( p_mkObject->type >= K_MK_SYSCALL_SYNCHRO_FIRST_ID ) && ( p_mkObject->type <= K_MK_SYSCALL_SYNCHRO_LAST_ID ) )
   {
      mk_call_synchronise ( p_mkObject, p_mkStatus );
   }

   /* Else if the system call is of type 'UNBLOCK' */
   else if ( ( p_mkObject->type >= K_MK_SYSCALL_UNBLOCK_FIRST_ID ) && ( p_mkObject->type <= K_MK_SYSCALL_UNBLOCK_LAST_ID ) )
   {
      mk_call_unblock ( p_mkObject, p_mkStatus );
   }

   /* Else if the system call is of type 'CREATE' */
   else if ( ( p_mkObject->type >= K_MK_SYSCALL_CREATE_FIRST_ID ) && ( p_mkObject->type <= K_MK_SYSCALL_CREATE_LAST_ID ) )
   {
      mk_call_create ( p_mkObject, p_mkStatus );
   }

   /* Else if the system call is of type 'DELETE' */
   else if ( ( p_mkObject->type >= K_MK_SYSCALL_DELETE_FIRST_ID ) && ( p_mkObject->type <= K_MK_SYSCALL_DELETE_LAST_ID ) )
   {
      mk_call_delete ( p_mkObject, p_mkStatus );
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

void mk_scheduler_handle ( void )
{
   T_mkSVCObject* l_svcObject;

   /* Retrieve the interrupt register value */
   uint32_t l_isr = g_mkScheduler.statusRegister.isr;
   /* Retrieve the SVC request */
   uint32_t l_svc = mk_svc_available ( &l_svcObject );

   /* If a system call has been performed */
   if ( l_svc == K_MK_SVC_FILLED )
   {
      /* Handle the system call */
      mk_scheduler_handleSVC ( l_svcObject, l_isr );

      /* Reset the interrupt register */
      g_mkScheduler.statusRegister.isr = 0;
   }

   else
   {
      /* Do nothing */
   }

   return;
}