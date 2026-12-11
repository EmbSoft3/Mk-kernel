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
* @file mk_call_disinherit.c
* @brief Definition of the mk_call_disinherit function.
* @date June 30, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_disinherit ( T_mkList* p_mkList, T_mkTask* p_mkTask )
{
   T_mkTask* l_owner;

   /* Retrieve the type of the synchronization object */
   uint32_t l_type = mk_call_type ( p_mkTask->synchro.object ) & ( uint32_t ) ( ~K_MK_AREA_PROTECTED );

   /* This function is executed by the scheduler when the timeout of a blocked task has expired. */
   /* The "object" pointer of the task points to the synchronization object which led to the blocking. */

   /* If the task has been blocked following a failed attempt to take a mutex */
   if ( l_type == K_MK_ID_MUTEX )
   {
      /* Retrieve the address of the owner task */
      l_owner = ( T_mkTask* ) ( *( ( T_mkAddr* ) p_mkTask->synchro.object + 2 ) );

      /* If the list of blocked tasks is empty and if a priority disinheritance must be performed */
      if ( ( p_mkList->current == K_MK_NULL ) && ( l_owner->attribute.priority != l_owner->attribute.currentPriority ) )
      {
         /* Change the list in which the task owning the mutex is stored (ready and blocked lists) */
         /* If no task is waiting for the mutex, the owner task retrieves its base priority */
         mk_call_swapList ( l_owner, l_owner->attribute.priority );
      }

      else
      {
         /* If a priority inheritance occurred and if the priority of the current task is higher */
         /* than the priority of the task at the head of the blocked list, the priority of the task */
         /* owning the mutex must be updated */
         if ( ( l_owner->attribute.priority != l_owner->attribute.currentPriority ) &&
              ( p_mkTask->attribute.currentPriority > p_mkList->current->attribute.currentPriority ) )
         {
            /* Change the list in which the task owning the mutex is stored (ready and blocked lists) */
            /* If the owner task is in the other lists, only the priority attribute is modified */
            mk_call_swapList ( l_owner, p_mkList->current->attribute.currentPriority );
         }

         /* Two cases are possible: no priority inheritance occurred, or the priority of the task */
         /* at the head of the list is higher than or equal to the priority of the current task */
         else
         {
            /* Do nothing */
         }
      }
   }

   else
   {
      /* Do nothing */
   }

   return;
}