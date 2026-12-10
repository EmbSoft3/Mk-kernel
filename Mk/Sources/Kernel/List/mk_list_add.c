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
* @file mk_list_add.c
* @brief Definition of the mk_list_add function.
* @date March 6, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_list_add ( T_mkList* p_mkList, T_mkTask* p_mkTask )
{
   /* If the list is empty */
   if ( p_mkList->current == K_MK_NULL )
   {
      /* Initialize the current task pointer */
      /* The first task inserted in the list must configure its */
      /* "next" and "previous" attributes so that it points to itself. */
      p_mkList->current = p_mkTask;
   }

   else
   {
      /* Do nothing */
   }

   /* Update the "next" and "previous" pointers of the new task */
   p_mkTask->previous [ K_MK_LIST_TASK ] = p_mkList->current->previous [ K_MK_LIST_TASK ];
   p_mkTask->next [ K_MK_LIST_TASK ] = p_mkList->current;

   /* Update the "next" and "previous" pointers of the current task */
   p_mkList->current->previous [ K_MK_LIST_TASK ]->next [ K_MK_LIST_TASK ] = p_mkTask;
   p_mkList->current->previous [ K_MK_LIST_TASK ] = p_mkTask;

   return;
}