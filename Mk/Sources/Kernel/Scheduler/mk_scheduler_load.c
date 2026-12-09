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
* @file mk_scheduler_load.c
* @brief Definition of the mk_scheduler_load function.
* @date November 13, 2026
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_scheduler_load ( void )
{
   uint32_t l_counter, l_elapsed;

   /* Retrieve the system timer value and the COUNT_FLAG bit */
   uint32_t l_sysTickValue = systick_getCountValue ( );
   uint32_t l_countFlag = systick_getCountFlag ( );

   /* Check if a system timer overflow occurred */
   if ( l_countFlag != 0 )
   {
      /* If a system timer overflow occurred, add the elapsed duration */
      /* from the previous cycle (g_mkScheduler.load.usTickRegister) */
      /* to the elapsed duration from the current cycle (g_mkScheduler.load.timerRegister - sysTickValue) */

      /* Record the task execution time during the previous window */
      g_mkScheduler.currentTask->load.value += g_mkScheduler.load.usTickRegister;

      /* Update the measurement duration */
      g_mkScheduler.load.usTickRegisterSum += g_mkScheduler.load.usTickRegister;

      /* Set the tick value to the system timer register */
      g_mkScheduler.load.usTickRegister = g_mkScheduler.load.timerRegister;

   }

   else
   {
      /* Do nothing */
   }

   /* The counter overflow did not occur or has just been handled */
   /* Update the CPU load over the current window */
   l_elapsed = g_mkScheduler.load.usTickRegister - l_sysTickValue;

   /* Record the task execution time */
   g_mkScheduler.currentTask->load.value += l_elapsed;

   /* Update the measurement duration */
   g_mkScheduler.load.usTickRegisterSum += l_elapsed;

   /* Check if a new tick was detected */
   if ( g_mkScheduler.tickRegister != g_mkScheduler.load.tickRegister )
   {
      g_mkScheduler.load.tickRegister += 1;
      g_mkScheduler.load.cycleRegister += 1;
   }

   else
   {
      /* Do nothing */
   }

   /* When K_MK_SCHEDULER_CPU_LOAD_RATE ticks have occurred, close the */
   /* calculation cycle and start a new one */
   if ( g_mkScheduler.load.cycleRegister == K_MK_SCHEDULER_CPU_LOAD_RATE )
   {
      /* Reset the cycle counter */
      g_mkScheduler.load.cycleRegister = 0;

      /* Publish the total measurement duration */
      g_mkScheduler.load.usTickRegisterLastSum = g_mkScheduler.load.usTickRegisterSum;
      g_mkScheduler.load.usTickRegisterSum = 0;

      /* Publish the idle task execution time */
      g_mkScheduler.idle.load.lastValue = g_mkScheduler.idle.load.value;
      g_mkScheduler.idle.load.value = 0;

      /* Publish the execution time of all tasks */
      for( l_counter = 0 ; l_counter < K_MK_SCHEDULER_MAX_NUMBER_OF_TASKS ; l_counter++ )
      {
         g_mkTaskPool.task [ l_counter ].load.lastValue = g_mkTaskPool.task [ l_counter ].load.value;
         g_mkTaskPool.task [ l_counter ].load.value = 0;
      }
   }

   else
   {
      /* Do nothing */
   }

   /* Update the system timer value */
   g_mkScheduler.load.usTickRegister = l_sysTickValue;

   return;
}