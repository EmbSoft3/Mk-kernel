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
* @file mk_call_delay.c
* @brief Definition of the mk_call_delay function.
* @date October 14, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_call_executeDelay ( T_mkTask* p_mkTask, uint32_t p_mkTick, uint32_t p_mkWakeTime, uint32_t p_mkStatus )
{
   /* Configure the delay attributes */
   p_mkTask->tick.count = p_mkTick;
   p_mkTask->tick.timeout = p_mkWakeTime;
   p_mkTask->tick.refTime = p_mkWakeTime;

   /* Configure the task attributes */
   p_mkTask->attribute.state = K_MK_STATE_DELAYED;

   /* Remove the current task from the list of tasks ready to be executed */
   mk_list_remove ( &g_mkScheduler.readyList [ p_mkTask->attribute.currentPriority ], p_mkTask, K_MK_LIST_TASK );

   /* Update the priority level if necessary */
   mk_call_decreasePriority ( &g_mkScheduler.readyList [ p_mkTask->attribute.currentPriority ], p_mkTask->attribute.currentPriority );

   /* Add the current task to the list of delayed tasks */
   mk_list_addTimeout ( &g_mkScheduler.delayList, p_mkTask );

   /* Trigger a context switch */
   mk_scheduler_pend ( p_mkStatus );

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_delay ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus )
{
   /* Retrieve the address of the current task */
   T_mkTask* l_task = ( T_mkTask* ) p_mkObject->data [ K_MK_OFFSET_TASK_CURRENT ];

   /* Determine the wake-up tick of the task */
   uint32_t l_wakeTime = g_mkScheduler.currentTask->tick.refTime + ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_TICK ];

   /* Check the validity of the address */
   p_mkObject->result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkTaskPool.task [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_TASKS,
                                                sizeof ( T_mkTask ), ( T_mkAddr ) l_task );

   /* If the task is valid */
   if ( ( p_mkObject->result == K_MK_OK ) && ( l_task->attribute.state != K_MK_STATE_DELETED ) )
   {
      /* If the timeout value is not located in another bounded space */
      if ( ( l_wakeTime > g_mkScheduler.currentTask->tick.refTime ) )
      {
         /* If the requested timeout is exceeded */
         if ( ( g_mkScheduler.tickRegister < g_mkScheduler.currentTask->tick.refTime ) || ( g_mkScheduler.tickRegister >= l_wakeTime ) )
         {
            /* The task must not be delayed */
            /* Update the reference tick */
            l_task->tick.refTime = g_mkScheduler.tickRegister;
         }

         else
         {
            /* Execute the delay sequence */
            mk_call_executeDelay ( p_mkObject->data [ K_MK_OFFSET_TASK_CURRENT ], ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_TICK ],
                                 l_wakeTime, p_mkStatus );
         }
      }

      else
      {
         /* If the requested timeout is exceeded */
         if ( ( g_mkScheduler.tickRegister < g_mkScheduler.currentTask->tick.refTime ) && ( g_mkScheduler.tickRegister >= l_wakeTime ) )
         {
            /* The task must not be delayed */
            /* Update the reference tick */
            l_task->tick.refTime = g_mkScheduler.tickRegister;
         }

         else
         {
            /* Execute the delay sequence */
            mk_call_executeDelay ( p_mkObject->data [ K_MK_OFFSET_TASK_CURRENT ], ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_TICK ],
                                 l_wakeTime, p_mkStatus );
         }
      }
   }

   else
   {
      p_mkObject->result = K_MK_ERROR_PARAM;
   }

   return;
}