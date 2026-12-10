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
* @file mk_init.c
* @brief Definition of the mk_init function.
* @date March 11, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_setPriority ( void )
{
   /* Configure the systick handler priority */
   nvic_setExceptionPriority ( K_NVIC_PRIORITY_SYSTICK, K_MK_SCHEDULER_BASE_PRIORITY );
   /* Configure the pendsv handler priority */
   nvic_setExceptionPriority ( K_NVIC_PRIORITY_PENDSV, K_MK_SCHEDULER_BASE_PRIORITY );
   /* Configure the memFault handler priority */
   nvic_setExceptionPriority ( K_NVIC_PRIORITY_MEMFAULT, K_MK_SCHEDULER_MASK_PRIORITY );
   /* Configure the svcall handler priority */
   nvic_setExceptionPriority ( K_NVIC_PRIORITY_SVCALL, K_MK_SCHEDULER_SVC_PRIORITY );

   /* Enable the FPU hardware interrupt */
   /* If this interrupt is not enabled, only divisions by zero of non-floating */
   /* point types are detected */
   nvic_enableRequest ( K_NVIC_FPU );

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_initFloatingPoint ( uint32_t p_type )
{
   /* Disable the FPU */
   /* Warning, if the FPU is enabled before this function is executed, */
   /* then disabling the FPU does not reconfigure the value assigned to the LR */
   /* register during an interrupt. As a result, the value 0xFFFFFFED is applied */
   /* instead of the value 0xFFFFFFFD */
   _fpu_disable ( );

   /* If the kernel must be initialized in floating mode */
   if ( p_type == K_MK_MODE_FLOATING )
   {
      /* Configure the FPU register preservation method */
      fpu_setPreservation ( K_FPU_AUTOMATIC_STATE_PRESERVATION_ENABLED );
      /* Enable the FPU */
      _fpu_enable ( K_FPU_ACCESS_FULL );
      /* Configure the FPU properties */
      _fpu_setProperty ( K_FPU_NAN_PROPAGATION_ENABLED | K_FPU_HALF_PRECISION_IEEE_FORMAT |
                         K_FPU_FLUSH_TO_ZERO_DISABLED  | K_FPU_ROUND_TO_NEAREST );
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

static void mk_initMainTask ( uint32_t* p_stack, uint32_t p_stackSize )
{
  
   /* Initialize the main stack attributes */
    g_mkScheduler.main.stack.base = &p_stack [ p_stackSize - 1 ];
    g_mkScheduler.main.stack.end  = &p_stack [ 0 ];
    g_mkScheduler.main.stack.top  = g_mkScheduler.main.stack.base;
    g_mkScheduler.main.stack.size = p_stackSize;

    /* Initialize the SVC pointer */
    g_mkScheduler.main.svc = ( T_mkAddr ) &g_mkSVCMainObject;
    /* Initialize the pool pointer */
    g_mkScheduler.main.pool = K_MK_NULL;
    /* Initialize the task owner */
    g_mkScheduler.main.owner = K_MK_NULL;
    /* Initialize the CPU load rate */
    g_mkScheduler.main.load.value = 0;

    /* Initialize the main task attributes */
    g_mkScheduler.main.attribute.type = K_MK_TYPE_PRIVILEGED;
    g_mkScheduler.main.attribute.identifier = K_MK_TASK_ID_MAIN;
    g_mkScheduler.main.attribute.state = K_MK_STATE_READY;
    g_mkScheduler.main.attribute.priority = 0;
    g_mkScheduler.main.attribute.currentPriority = 0;
    g_mkScheduler.main.function.address =  K_MK_NULL;
    g_mkScheduler.main.function.argument = K_MK_NULL;
    g_mkScheduler.main.next[ K_MK_LIST_TASK ] = &g_mkScheduler.main;
    g_mkScheduler.main.next[ K_MK_LIST_SYNC ] = &g_mkScheduler.main;
    g_mkScheduler.main.previous[ K_MK_LIST_TASK ] = &g_mkScheduler.main;
    g_mkScheduler.main.previous[ K_MK_LIST_SYNC ] = &g_mkScheduler.main;

    return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_initIdleTask ( void )
{
   /* Initialize the idle stack attributes */
   g_mkScheduler.idle.stack.base = &g_mkIdleStack [ K_MK_TASK_IDLE_STACK_SIZE - 1 ];
   g_mkScheduler.idle.stack.end  = &g_mkIdleStack [ 0 ];
   g_mkScheduler.idle.stack.top  = g_mkScheduler.idle.stack.base;
   g_mkScheduler.idle.stack.size = K_MK_TASK_IDLE_STACK_SIZE;

   /* Initialize the SVC pointer */
   g_mkScheduler.idle.svc = ( T_mkAddr ) &g_mkSVCIdleObject;
   /* Initialize the pool pointer */
   g_mkScheduler.idle.pool = K_MK_NULL;
   /* Initialize the task owner */
   g_mkScheduler.idle.owner = K_MK_NULL;
   /* Initialize the CPU load rate */
   g_mkScheduler.idle.load.value = 0;

   /* Initialize the idle task attributes */
   g_mkScheduler.idle.attribute.type = K_MK_TYPE_PRIVILEGED;
   g_mkScheduler.idle.attribute.identifier = K_MK_TASK_ID_IDLE;
   g_mkScheduler.idle.attribute.state = K_MK_STATE_READY;
   g_mkScheduler.idle.attribute.priority = 0;
   g_mkScheduler.idle.attribute.currentPriority = 0;
   g_mkScheduler.idle.function.address = K_MK_NULL;
   g_mkScheduler.idle.function.argument = K_MK_NULL;
   g_mkScheduler.idle.next[ K_MK_LIST_TASK ] = &g_mkScheduler.idle;
   g_mkScheduler.idle.next[ K_MK_LIST_SYNC ] = &g_mkScheduler.idle;
   g_mkScheduler.idle.previous[ K_MK_LIST_TASK ] = &g_mkScheduler.idle;
   g_mkScheduler.idle.previous[ K_MK_LIST_SYNC ] = &g_mkScheduler.idle;

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

static void mk_initKernelCallback ( void )
{
   /* Initialize the kernel callback functions */
   g_mkKernelCallback.busFault = K_MK_NULL;
   g_mkKernelCallback.handleFault = K_MK_NULL;
   g_mkKernelCallback.hardFault = K_MK_NULL;
   g_mkKernelCallback.kernelFault = K_MK_NULL;
   g_mkKernelCallback.memFault = K_MK_NULL;
   g_mkKernelCallback.rightFault = K_MK_NULL;
   g_mkKernelCallback.stackFault = K_MK_NULL;
   g_mkKernelCallback.usageFault = K_MK_NULL;
   g_mkKernelCallback.fpuFault = K_MK_NULL;
   g_mkKernelCallback.callbackFault = K_MK_NULL;

   return;
}

/**
 * @internal
 * @brief
 * @endinternal
 */

T_mkCode mk_init ( uint32_t p_mkType, uint32_t* p_mkStack, uint32_t p_mkStackSize )
{
   T_mkCode l_result;
   uint32_t l_counter;

   /* Determination of the validity of the parameters */
   if ( ( p_mkStack != K_MK_NULL ) && ( p_mkStackSize != 0 ) )
   {
      T_mkList *l_list = &g_mkScheduler.readyList [ 0 ];

      /* Initialize the callback handlers */
      mk_initKernelCallback ( );
      /* Initialize the idle task */
      mk_initIdleTask ( );
      /* Initialize the main task */
      mk_initMainTask ( p_mkStack, p_mkStackSize );

      /* Initialize the dynamic task allocation area */
      l_result = mk_memory_init ( );

      /* If the initialization has succeeded */
      if ( l_result == K_MK_OK )
      {
         /* For the number of lists contained in the scheduler */
         for ( l_counter = 0 ; l_counter < ( K_MK_SCHEDULER_PRIORITY_NUMBER + 3 ) ; l_counter++ )
         {
            l_list->current = K_MK_NULL;
            l_list++;
         }

         /* Record the address of the current task. */
         g_mkScheduler.currentTask = &g_mkScheduler.main;
         /* Initialize the task counter */
         g_mkScheduler.taskCounter = 0;

         /* Initialize the scheduler registers */
         g_mkScheduler.priorityRegister = 0;
         g_mkScheduler.tickRegister = 0;
         g_mkScheduler.load.cycleRegister = 0;
         g_mkScheduler.load.timerRegister = 0;
         g_mkScheduler.load.usTickRegister = 0;
         g_mkScheduler.load.usTickRegisterSum = 0;
         g_mkScheduler.load.usTickRegisterLastSum = 0;
         g_mkScheduler.load.tickRegister = 0xFFFFFFFF;

         /* Initialize the scheduler status register */
         g_mkScheduler.statusRegister.type = ( uint32_t ) ( p_mkType & 0x01 );
         g_mkScheduler.statusRegister.reserved = 0;
         g_mkScheduler.statusRegister.started = 0;
         g_mkScheduler.statusRegister.idle = 0;
         g_mkScheduler.statusRegister.locked = 0;
         g_mkScheduler.statusRegister.isr = 0;
         g_mkScheduler.statusRegister.initialized = 1;

         /* Configure the interrupt priorities */
         mk_setPriority ( );

         /* Configure the FPU */
         mk_initFloatingPoint ( p_mkType );
      }

      else
      {
         /* Do nothing */
      }
   }

   else
   {
      l_result = K_MK_ERROR_PARAM;
   }

   return ( l_result );
}