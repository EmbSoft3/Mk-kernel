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
* @file mk_restart.c
* @brief Definition of the mk_restart function.
* @date March 23, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

T_mkCode mk_restart ( uint32_t p_mkTick )
{
   T_mkCode l_result = K_MK_OK;
   uint32_t l_counter;
   uint32_t l_right;

   /* If the kernel is initialized and the idle task is configured */
   if ( ( g_mkScheduler.statusRegister.initialized == 1 ) &&
        ( g_mkScheduler.statusRegister.started == 0 ) && ( g_mkScheduler.statusRegister.idle == 1 )  )
   {
      /* Retrieve the execution rights */
      l_right = _mk_scheduler_privileged ( );

      /* If the execution rights are sufficient */
      if ( l_right == K_MK_MODE_HANDLER )
      {
         /* Enter the critical section */
         /* There is no need to retrieve the mask value because this function cannot */
         /* be executed in an interrupt vector. */
         ( void ) _mk_scheduler_mask ( K_MK_SCHEDULER_MASK_PRIORITY );

         /* Rebuild the priority register */
         for ( l_counter = 1 ; l_counter < ( K_MK_SCHEDULER_PRIORITY_NUMBER + 1 ) ; l_counter++ )
         {
            /* If tasks are present in the analyzed list */
            if ( g_mkScheduler.readyList [ l_counter ].current != K_MK_NULL )
            {
               /* Update the priority register */
               g_mkScheduler.priorityRegister |= ( uint32_t ) ( 1 << ( l_counter - 1 ) );
            }

            else
            {
               /* Do nothing */
            }
         }

         /* Reference the idle task in the list of tasks */
         /* ready to be executed */
         g_mkScheduler.readyList [ 0 ].current = &g_mkScheduler.idle;

         /* Update the status register */
         g_mkScheduler.statusRegister.started = 1;

         /* If the system timer must be initialized */
         if ( p_mkTick != 0 )
         {
            /* Configure the comparison values */
            g_mkScheduler.load.timerRegister = p_mkTick;
            g_mkScheduler.load.usTickRegister = p_mkTick;

            /* Initialize and enable the system timer */
            mk_scheduler_enableSysTick ( p_mkTick );
         }

         else
         {
            /* Do nothing */
         }

         /* Exit the critical section */
         _mk_scheduler_unmask ( K_MK_SCHEDULER_IDLE_PRIORITY );

         /* Trigger a context switch */
         nvic_setPendingException ( K_NVIC_PENDING_PENDSV );
      }

      else
      {
         l_result = K_MK_ERROR_RIGHT;
      }
   }

   else
   {
      l_result = K_MK_ERROR_INIT;
   }

   return ( l_result );
}