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
* @file mk_call_createCallbackFunction.c
* @brief Definition of the mk_call_createCallbackFunction function.
* @date September 6, 2020
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_createCallbackFunction ( T_mkSVCObject* p_mkObject )
{
   T_mkCallback* l_callback = K_MK_NULL;
   uint32_t l_index;
   
   /* Retrieve the callback function protection level */
   uint32_t l_areaType = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_AREA_TYPE ];
   
   /* Retrieve the handler address */
   T_mkCallbackHandler* l_handler = ( T_mkCallbackHandler* ) p_mkObject->data [ K_MK_OFFSET_SYNC_HANDLE ];
   /* Retrieve the function address */
   T_mkCallbackFunction l_function = ( T_mkCallbackFunction ) _mk_call_addrToCallback ( p_mkObject->data [ K_MK_OFFSET_FUNCTION ] );
   
   /* Retrieve the execution rights of the current task */
   uint32_t l_right = _mk_scheduler_privileged ( );

   /* Check the validity of the address */
   p_mkObject->result = mk_call_isValidHandle ( ( T_mkAddr ) &g_mkCallbackHandlerPool.handler [ 0 ],
                                                K_MK_SCHEDULER_MAX_NUMBER_OF_CALLBACK_HANDLERS, sizeof ( T_mkCallbackHandler), ( T_mkAddr ) l_handler );

   /* If the parameters are valid */
   if ( ( p_mkObject->result == K_MK_OK ) && ( l_handler->createByAddr != K_MK_INVALID_HANDLE ) && ( l_function != K_MK_NULL ) )
   {
      /* Retrieve the index of the new callback function */
      l_index = _clearLeadingZero ( ( uint32_t ) ( ~ ( l_handler->identifier | K_MK_EVENT_AND | K_MK_EVENT_CLEAR ) ) );

      /* If the maximum number of callback functions has not been allocated */
      if ( l_index != 0 )
      {
         /* If the task has sufficient rights to execute the system call */
         if ( ( l_right != K_MK_MODE_THREAD ) || ( ( l_right == K_MK_MODE_THREAD ) &&
            ( ( l_handler->type & K_MK_AREA_PROTECTED ) == K_MK_AREA_UNPROTECTED ) && ( ( l_areaType & K_MK_AREA_PROTECTED ) == K_MK_AREA_UNPROTECTED ) ) )
         {
            /* Allocate a callback function in the privileged area */
            l_callback = mk_pool_alloc ( &g_mkCallbackFunctionPool.pool, K_MK_POOL_CLEAR );

            /* If no error occurred */
            if ( l_callback != K_MK_NULL )
            {
               /* Configure the type of the callback function */
               l_callback->type = K_MK_ID_CALLBACK_FUNCTION | ( l_areaType & K_MK_AREA_PROTECTED );
               /* Write the address of the object owner */
               l_callback->createByAddr = g_mkScheduler.currentTask->owner;
               /* Write the address of the callback function */
               l_callback->addr = _mk_call_callbackToAddr ( l_function );
               /* Write the address of the callback handler */
               l_callback->handler = l_handler;
               /* Assign the identifier to the callback function */
               l_callback->identifier = ( uint32_t ) ( 1 << ( l_index - 1 ) );
               /* Update the identification register of the handler */
               l_handler->identifier |= ( uint32_t ) ( 1 << ( l_index - 1 ) );
            }

            else
            {
               p_mkObject->result = K_MK_ERROR_MALLOC;
            }
         }

         else
         {
            /* Trigger the routine handling the rights errors */
            mk_handler_rightFault ( );

            p_mkObject->result = K_MK_ERROR_RIGHT;
         }
      }

      else
      {
         p_mkObject->result = K_MK_ERROR_MALLOC;
      }
   }

   else
   {
      p_mkObject->result = K_MK_ERROR_PARAM;
   }

   /* Write the result */
   p_mkObject->handle = ( T_mkAddr ) l_callback;

   return;
}