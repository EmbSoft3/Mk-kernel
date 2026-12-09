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
* @file mk_task_create.c
* @brief Definition of the mk_task_create function.
* @date March 4, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static uint32_t mk_task_checkRight ( uint32_t p_mkType )
{
   /* Determination of the rights level assigned to the task to allocate */
   uint32_t l_result = _mk_scheduler_privileged ( );
   l_result &= ( p_mkType & K_MK_TYPE_PRIVILEGED );
   return ( ! l_result );
}

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkCode mk_task_checkType ( uint32_t p_mkType )
{
   T_mkCode l_result = K_MK_OK;
   /* If the kernel is running in non-floating mode and the user attempts to create a floating task */
   if ( ( g_mkScheduler.statusRegister.type == K_MK_MODE_DEFAULT ) && ( ( p_mkType & K_MK_TYPE_FLOATING ) == K_MK_TYPE_FLOATING ) )
   {
      l_result = K_MK_ERROR_PARAM;
   }

   else
   {
      /* Do nothing */
   }

   return ( l_result );
}

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkCode mk_task_checkStackSize ( T_mkStack* p_mkStack, T_mkPool* p_mkPool, uint32_t p_mkType )
{
   uint32_t l_result = K_MK_ERROR_MALLOC;
   /* Declaration of a variable storing the minimum size of the stack */
   uint32_t l_stackSize = mk_stack_getMinSize ( p_mkType );

   /* If the stack is static */
   if ( p_mkStack != K_MK_NULL )
   {
      /* If the stack size is sufficient to save a context */
      if ( p_mkStack->size >= l_stackSize )
      {
         l_result = K_MK_OK;
      }

      else
      {
         /* Do nothing */
      }
   }

   /* Else if the stack is dynamically allocated */
   else if ( p_mkPool != K_MK_NULL )
   {
      /* If the stack size is sufficient to save a context */
      if ( p_mkPool->size >= l_stackSize )
      {
         l_result = K_MK_OK;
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

   return ( l_result );
}

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkSVCObject* mk_task_call ( T_mkStack* p_mkStack, T_mkPool* p_mkPool, T_mkTaskCtrlBlock* p_mkAttribute, T_mkAddress p_mkFunction, T_mkAddr p_mkArg )
{
   T_mkSVCObject l_svc;
   T_mkSVCObject* l_result;

   /* Write the system call type in the SVC handler */
   l_svc.type = K_MK_SYSCALL_CREATE_TASK_FUNCTION;

   /* Analysis of the stack allocation type */
   if ( p_mkPool != K_MK_NULL )
   {
      /* Write the stack address */
      l_svc.data [ K_MK_OFFSET_STACK_BUF ] = ( T_mkAddr ) ( p_mkPool );
      /* Update of the type of the task to create */
      p_mkAttribute->type |= K_MK_TYPE_DYNAMIC;
   }

   else
   {
      /* Write the stack address */
      l_svc.data [ K_MK_OFFSET_STACK_BUF ] = ( T_mkAddr ) ( p_mkStack->end );
      /* Write the stack size */
      l_svc.data [ K_MK_OFFSET_STACK_SIZE ] = ( T_mkAddr ) ( p_mkStack->size );
   }

   /* Write the task attributes */
   l_svc.data [ K_MK_OFFSET_ID ] = ( T_mkAddr ) ( p_mkAttribute->id );
   l_svc.data [ K_MK_OFFSET_PRIORITY ] = ( T_mkAddr ) ( p_mkAttribute->priority );
   l_svc.data [ K_MK_OFFSET_TYPE ] = ( T_mkAddr ) ( p_mkAttribute->type );
   l_svc.data [ K_MK_OFFSET_OWNER ] =  ( T_mkAddr ) ( p_mkAttribute->owner );
   /* Write the address of the startup routine and its argument */
   l_svc.data [ K_MK_OFFSET_FUNCTION ] = ( T_mkAddr ) _mk_call_funcToAddr ( p_mkFunction );
   l_svc.data [ K_MK_OFFSET_ARG ] = ( T_mkAddr ) ( p_mkArg );

   /* Reference the system call in the SVC handler and trigger it */
   l_result = mk_svc_set ( &l_svc );
   _mk_svc_call ( );

   return ( l_result );
}

/**
 * @internal
 * @brief
 * @endinternal
 */

T_mkCode mk_task_create ( T_mkTask** p_mkHandle, T_mkStack* p_mkStack, T_mkPool* p_mkPool, T_mkTaskCtrlBlock* p_mkAttribute, T_mkAddress p_mkFunction, T_mkAddr p_mkArg )
{
   T_mkCode l_result = K_MK_OK;
   T_mkSVCObject* l_svcPnt;
   uint32_t l_mask, l_right;
   
   /* Retrieve the interrupt status */
   uint32_t l_isr = mk_scheduler_isr ( );
   /* Analyze the task type */
   T_mkCode l_type = mk_task_checkType ( p_mkAttribute->type );

   /* Determination of the validity of the input parameters */
   if ( ( p_mkHandle != K_MK_NULL ) &&
        ( p_mkAttribute->priority <= K_MK_SCHEDULER_PRIORITY_NUMBER ) && ( p_mkAttribute->priority != 0 ) && ( ! ( ( p_mkStack == K_MK_NULL ) && ( p_mkPool == K_MK_NULL ) ) ) &&
        ( p_mkFunction != K_MK_NULL ) && ( l_type == K_MK_OK ) )
   {
      /* Launch of the rights analysis */
      l_right = mk_task_checkRight ( p_mkAttribute->type );

      /* It is necessary to check that a task running in a non-privileged manner */
      /* does not request the creation of a privileged task. */
      if ( ( l_isr != K_MK_ISR_NO ) || ( l_right == K_MK_TYPE_PRIVILEGED ) )
      {
         /* Verification of the stack size */
         l_result = mk_task_checkStackSize ( p_mkStack, p_mkPool, ( p_mkAttribute->type & K_MK_TYPE_FLOATING ) );

         /* If the size is valid */
         if ( l_result == K_MK_OK )
         {
            /* Initialization of the task pointer */
            *p_mkHandle = 0;
            
            /* Reset of the unused bits of the type field */
            p_mkAttribute->type &= ( K_MK_TYPE_FLOATING_PRIVILEGED );
            
            /* Enter the critical section */
            /* The mask value must be retrieved because this function can be */
            /* executed in an interrupt vector. */
            /* This function has no effect when executed in Thread mode. */
            l_mask = _mk_scheduler_maskFromIsr ( K_MK_SCHEDULER_MASK_PRIORITY );
            
            /* Trigger an SVC request */
            l_svcPnt = mk_task_call ( p_mkStack, p_mkPool, p_mkAttribute, p_mkFunction, p_mkArg );
            
            /* Exit the critical section */
            /* This function has no effect when executed in Thread mode. */
            _mk_scheduler_unmaskFromIsr ( l_mask );

            /* If the system call completed successfully */
            if ( l_svcPnt->result == K_MK_OK )
            {
               /* If the instance is null, then an allocation error occurred */
               if ( ( l_svcPnt->handle == K_MK_NULL ) )
               {
                  l_result = K_MK_ERROR_MALLOC;
               }

               else
               {
                  /* Retrieve the task instance */
                  *p_mkHandle = l_svcPnt->handle;
               }
            }

            else
            {
               l_result = l_svcPnt->result;
            }
         }

         else
         {
            /* Do nothing */
            /* The K_MK_ERROR_MALLOC error is already configured */
         }         
      }

      else
      {
         l_result = K_MK_ERROR_RIGHT;
      }
   }

   else
   {
      l_result = K_MK_ERROR_PARAM;
   }

   return ( l_result );
}