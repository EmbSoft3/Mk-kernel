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
* @file mk_call_createCallbackHandler.c
* @brief Definition of the mk_call_createCallbackHandler function.
* @date September 6, 2020
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_createCallbackHandler ( T_mkSVCObject* p_mkObject )
{
   T_mkCallbackHandler* l_handler = K_MK_NULL;

   /* Retrieve the protection level of the handler */
   uint32_t l_areaType = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_AREA_TYPE ];

   /* Retrieve the execution level of the current task */
   uint32_t l_right = _mk_scheduler_privileged ( );

   p_mkObject->result = K_MK_OK;

   /* Initialize the event field */
   p_mkObject->data [ K_MK_OFFSET_AREA_TYPE ] = ( T_mkAddr ) l_areaType;
   p_mkObject->data [ K_MK_OFFSET_TYPE ] = ( T_mkAddr ) K_MK_ID_EVENT_MULTI;
   p_mkObject->data [ K_MK_OFFSET_PARAM_OBJECT ] = 0;

   /* Create an event field */
   mk_call_createEvent ( p_mkObject );

   /* If the event has been allocated */
   if ( p_mkObject->handle != K_MK_NULL )
   {
      /* Allocate a handler in the privileged space */
      l_handler = mk_pool_alloc ( &g_mkCallbackHandlerPool.pool, K_MK_POOL_CLEAR );

      /* If no error occurred */
      if ( l_handler != K_MK_NULL )
      {
         /* Initialize the attributes of the callback handler */
         l_handler->type = K_MK_ID_CALLBACK_HANDLER | ( l_areaType & K_MK_AREA_PROTECTED );
         l_handler->identifier = 0;
         l_handler->event = ( T_mkEvent* ) p_mkObject->handle;
         l_handler->createByAddr = g_mkScheduler.currentTask->owner;

         /* If the system call was triggered in a privileged context */
         if ( ( l_right != K_MK_MODE_THREAD ) && ( ( l_areaType & K_MK_AREA_PROTECTED ) == K_MK_AREA_PROTECTED ) )
         {
            /* Write the address of the message box (privileged) */
            l_handler->mail = g_mkPrivilegedCallbackManager.mail;
         }

         else
         {
            /* Write the address of the message box (non-privileged) */
            l_handler->mail = g_mkUnPrivilegedCallbackManager.mail;
         }
      }

      else
      {
         /* Free the allocated memory */
         ( void ) mk_pool_free ( &g_mkEventPool.pool, ( T_mkAddr ) p_mkObject->handle );
         
         p_mkObject->result = K_MK_ERROR_MALLOC;
      }
   }

   else
   {
      /* Do nothing */
   }

   /* Write the result */
   p_mkObject->handle = ( T_mkAddr ) l_handler;

   return;
}