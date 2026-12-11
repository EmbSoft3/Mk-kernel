/**
*
* @copyright Copyright (C) 2026 RENARD Mathieu. All rights reserved.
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
* @file mk_call_getTaskLoad.c
* @brief Definition of the mk_call_getTaskLoad function.
* @date November 19, 2026
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_getTaskLoad ( T_mkSVCObject* p_mkObject )
{
   /* Retrieve the address of the task */
   T_mkTask* l_task = ( T_mkTask* ) p_mkObject->data [ K_MK_OFFSET_TASK_HANDLE ];

   /* Initialize the result */
   p_mkObject->handle = ( T_mkAddr ) ( uint32_t ) 0;

   /* If the CPU load of the idle task is requested */
   /* The idle task is not in the task pool. It is handled separately so that the address check below does not reject it */
   if ( l_task == &g_mkScheduler.idle )
   {
      /* Reset the return variable */
      p_mkObject->result = K_MK_OK;
   }

   else
   {
      /* Check the validity of the address */
      p_mkObject->result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkTaskPool.task [ 0 ], K_MK_SCHEDULER_MAX_NUMBER_OF_TASKS,
                                                   sizeof ( T_mkTask ), ( T_mkAddr ) l_task );
   }

   /* If the instance is valid */
   if ( p_mkObject->result == K_MK_OK )
   {
      /* If the CPU load can be computed */
      if ( g_mkScheduler.load.usTickRegisterLastSum != 0 )
      {
         p_mkObject->handle = ( T_mkAddr ) ( uint32_t ) ( ( l_task->load.lastValue * 100 ) / ( g_mkScheduler.load.usTickRegisterLastSum ) );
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