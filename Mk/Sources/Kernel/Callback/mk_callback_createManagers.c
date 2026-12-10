/**
*
* @copyright Copyright (C) 2020-2026 RENARD Mathieu. All rights reserved.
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
* @file mk_callback_createManagers.c
* @brief Definition of the mk_callback_createManagers function.
* @date September 6, 2020
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkCode mk_callback_createMail ( T_mkCallbackManager* p_mkHandler, uint32_t p_mkRight )
{
   T_mkCode l_result;

   /* Initialize the memory space allocated to the message box */
   l_result = mk_pool_initArea ( &p_mkHandler->mailArea, p_mkHandler->mailBuf, K_MK_CALLBACK_MESSAGE_AREA_SIZE );

   /* If no error occurred */
   if ( l_result == K_MK_OK )
   {
      /* If a protected message box must be created */
      if ( p_mkRight == K_MK_TYPE_PRIVILEGED )
      {
         /* Initialize a protected message box */
         l_result = mk_mail_create ( &p_mkHandler->mail, K_MK_AREA_PROTECTED, &p_mkHandler->mailArea, K_MK_CALLBACK_MESSAGE_SIZE, K_MK_CALLBACK_MESSAGES_NUMBER );
      }

      else
      {
         /* Initialize an unprotected message box */
         l_result = mk_mail_create ( &p_mkHandler->mail, K_MK_AREA_UNPROTECTED, &p_mkHandler->mailArea, K_MK_CALLBACK_MESSAGE_SIZE, K_MK_CALLBACK_MESSAGES_NUMBER );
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

static T_mkCode mk_callback_createTask ( T_mkCallbackManager* p_mkHandler, uint32_t p_mkIdentifier, uint32_t p_mkRight, uint32_t p_mkStackType, uint32_t p_mkPriority )
{
   T_mkCode l_result;
   T_mkTaskCtrlBlock l_taskCtrlBlock;

   /* Write a pattern in the manager stack */
   _writeWords ( p_mkHandler->stackBuf, K_MK_TASK_STACK_PATTERN, K_MK_CALLBACK_STACK_SIZE );

   /* Initialize the task stack */
   l_result = mk_stack_create ( &p_mkHandler->stack, p_mkStackType, p_mkHandler->stackBuf, K_MK_CALLBACK_STACK_SIZE );

   /* If the initialization succeeded */
   if ( l_result == K_MK_OK )
   {
      /* Configure the control block of the new task */
      l_result = mk_task_setTaskCtrlBlock ( &l_taskCtrlBlock, p_mkRight, p_mkIdentifier, p_mkPriority, K_MK_NULL );

      /* If no error occurred */
      if ( l_result == K_MK_OK )
      {
         /* Initialize the task */
         l_result = mk_task_create ( &p_mkHandler->task, &p_mkHandler->stack, K_MK_NULL, &l_taskCtrlBlock, mk_callback, ( T_mkAddr ) p_mkHandler );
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

static T_mkCode mk_callback_createManager ( T_mkCallbackManager* p_mkHandler, uint32_t p_mkIdentifier, uint32_t p_mkRight, uint32_t p_mkStackType, uint32_t p_mkPriority )
{
   T_mkCode l_result;

   /* Create the message box of the callback manager */
   l_result = mk_callback_createMail ( p_mkHandler, p_mkRight );

   /* If no error occurred */
   if ( l_result == K_MK_OK )
   {
      /* Create the task of the callback manager */
      l_result = mk_callback_createTask ( p_mkHandler, p_mkIdentifier, p_mkRight, p_mkStackType, p_mkPriority );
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

T_mkCode mk_callback_createManagers ( uint32_t p_mkStackType )
{
   T_mkCode l_result;

   /* If the scheduler is initialized */
   if ( g_mkScheduler.statusRegister.initialized == 1 )
   {
      /* Remove the privileged rights. Only the type (floating, non-floating) is kept */
      p_mkStackType = ( uint32_t ) ( p_mkStackType & ( uint32_t ) ( ~K_MK_TYPE_PRIVILEGED ) );

      /* Create the privileged manager */
      l_result = mk_callback_createManager ( &g_mkPrivilegedCallbackManager,
                                             K_MK_TASK_ID_CALLBACK_PRIVILEGED, K_MK_TYPE_PRIVILEGED | p_mkStackType, p_mkStackType, K_MK_CALLBACK_PRIVILEGED_PRIORITY );

      /* If no error occurred */
      if ( l_result == K_MK_OK )
      {
         /* Create the non-privileged manager */
         l_result = mk_callback_createManager ( &g_mkUnPrivilegedCallbackManager,
                                                K_MK_TASK_ID_CALLBACK_UNPRIVILEGED, K_MK_TYPE_DEFAULT | p_mkStackType, p_mkStackType, K_MK_CALLBACK_UNPRIVILEGED_PRIORITY );
      }

      else
      {
         /* Do nothing */
      }
   }

   else
   {
      l_result = K_MK_ERROR_INIT;
   }

   return ( l_result );
}