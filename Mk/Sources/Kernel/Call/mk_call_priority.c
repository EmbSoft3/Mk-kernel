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
* @file mk_call_priority.c
* @brief Definition of the mk_call_priority function.
* @date July 7, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_call_modifyPriority ( T_mkTask* p_mkTask, uint32_t p_mkNewPriority )
{
   /* Retrieve the old priority of the task */
   uint32_t l_oldPriority = p_mkTask->attribute.priority;

   /* Configure the new priority */
   p_mkTask->attribute.priority = p_mkNewPriority;
   p_mkTask->attribute.currentPriority = p_mkNewPriority;

   /* If the task is in the list of tasks ready to be executed */
   if ( ( p_mkTask->attribute.state & K_MK_STATE_READY ) == K_MK_STATE_READY )
   {
      /* Swap the task between the ready lists */
      mk_call_swapToReadyList ( p_mkTask, l_oldPriority, p_mkNewPriority );
   }

   /* The task is suspended or delayed */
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

static void mk_call_executePriority ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   /* Retrieve the address of the task whose priority must be modified */
   T_mkTask* l_task = p_mkObject->data [ K_MK_OFFSET_TASK_HANDLE ];

   /* Retrieve the new priority */
   uint32_t l_newPriority = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_PRIORITY ];

   /* Retrieve the maximum priority level of the scheduler */
   uint32_t l_schedulerPriority = _mk_scheduler_priority ( );

   /* Retrieve the execution rights */
   uint32_t l_result = mk_call_isProtectedTask ( l_task, p_mkStatus );

   /* If the task has sufficient rights to perform the system call */
   if ( l_result == K_MK_AREA_UNPROTECTED )
   {
      /* If the task has not undergone a priority inheritance */
      if ( l_task->attribute.priority == l_task->attribute.currentPriority )
      {
         /* Modify the priority of the task */
         mk_call_modifyPriority ( l_task, l_newPriority );

         /* If a context switch must be performed */
         if ( l_newPriority > l_schedulerPriority )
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
         p_mkObject->result = K_MK_ERROR_PARAM;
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

void mk_call_priority ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   /* Retrieve the address of the task */
   T_mkTask* l_task = p_mkObject->data [ K_MK_OFFSET_TASK_HANDLE ];

   /* Check the validity of the address */
   p_mkObject->result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkTaskPool.task [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_TASKS,
                                                sizeof ( T_mkTask ), ( T_mkAddr ) l_task );

   /* If the task is valid */
   if ( ( p_mkObject->result == K_MK_OK ) && ( l_task->attribute.state != K_MK_STATE_DELETED ) )
   {
      /* If the task whose priority must be modified does not own a mutex (this avoids handling */
      /* the priority inheritance mechanism) and if its state is READY, DELAYED or SUSPENDED */
      /* (a blocked task is rejected) */
      if ( ( l_task->synchro.mutex == K_MK_NULL ) && ( ( l_task->attribute.state & K_MK_STATE_READY_DELAYED_SUSPENDED ) > 0 ) &&
         ( ( l_task->attribute.state & K_MK_STATE_BLOCKED ) == 0 ) )
      {
         /* Execute the priority modification sequence */
         mk_call_executePriority ( p_mkObject, p_mkStatus );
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