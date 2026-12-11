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
* @file mk_call_resume.c
* @brief Definition of the mk_call_resume function.
* @date July 6, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_call_executeResume ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   /* Retrieve the address of the task to resume */
   T_mkTask* l_task = p_mkObject->data [ K_MK_OFFSET_TASK_HANDLE ];

   /* Retrieve the execution rights */
   uint32_t l_result = mk_call_isProtectedTask ( l_task, p_mkStatus );

   /* If the task has sufficient rights to perform the system call */
   if ( l_result == K_MK_AREA_UNPROTECTED )
   {
      /* Configure the state of the task */
      l_task->attribute.state = K_MK_STATE_READY;

      /* Remove the task from the list of suspended tasks */
      mk_list_remove ( &g_mkScheduler.suspendList, l_task, K_MK_LIST_TASK );

      /* Add the task to the list of tasks ready to be executed */
      mk_list_add ( &g_mkScheduler.readyList [ l_task->attribute.currentPriority ], l_task );

      /* Update the current priority level */
      mk_call_increasePriority ( l_task->attribute.currentPriority );

      /* If a context switch is required */
      if ( l_task->attribute.currentPriority > g_mkScheduler.currentTask->attribute.currentPriority )
      {
         /* Trigger a context switch */
         mk_scheduler_pend ( p_mkStatus );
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

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_resume ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   /* Retrieve the address of the task */
   T_mkTask* l_task = ( T_mkTask* ) p_mkObject->data [ K_MK_OFFSET_TASK_HANDLE ];

   /* Check the validity of the address */
   p_mkObject->result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkTaskPool.task [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_TASKS,
                                                sizeof ( T_mkTask ), ( T_mkAddr ) l_task );

   /* If the task is valid */
   if ( ( p_mkObject->result == K_MK_OK ) && ( l_task->attribute.state != K_MK_STATE_DELETED ) )
   {
      /* If the task to resume is in the suspended state */
      if ( l_task->attribute.state == K_MK_STATE_SUSPENDED )
      {
         /* Execute the task resume sequence */
         mk_call_executeResume ( p_mkObject, p_mkStatus );
      }

      else
      {
         p_mkObject->result = K_MK_ERROR_PARAM;
      }
   }

   else
   {
      p_mkObject->result = K_MK_ERROR_PARAM;
   }

   return;
}