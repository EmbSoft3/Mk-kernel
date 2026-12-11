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
* @file mk_call_inherit.c
* @brief Definition of the mk_call_inherit function.
* @date June 30, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_inherit ( T_mkTask* p_mkTask )
{
   T_mkTask* l_owner;

   /* Retrieve the type of the synchronization object */
   uint32_t l_type = mk_call_type ( p_mkTask->synchro.object ) & ( uint32_t ) ( ~K_MK_AREA_PROTECTED );

   /* This function is executed when the current task has failed to obtain a synchronization object. */
   /* The synchronization object is stored in this task through the mk_call_block function. */

   /* If the synchronization object is a mutex */
   if ( l_type == K_MK_ID_MUTEX )
   {
      /* Retrieve the address of the owner task */
      l_owner = ( T_mkTask* ) ( * ( ( T_mkAddr* ) p_mkTask->synchro.object + 2 ) );

      /* Store the address of the mutex in the current task */
      p_mkTask->synchro.mutex = p_mkTask->synchro.object;

      /* If a priority inheritance must be performed */
      if ( p_mkTask->attribute.currentPriority > l_owner->attribute.currentPriority )
      {
         /* Change the list in which the task owning the mutex is stored (ready and blocked lists) */
         /* If the owner task is in the other lists, only the priority attribute is modified */
         mk_call_swapList ( l_owner, p_mkTask->attribute.currentPriority );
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

   return;
}