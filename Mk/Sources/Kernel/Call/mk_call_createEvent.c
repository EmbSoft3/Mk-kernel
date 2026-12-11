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
* @file mk_call_createEvent.c
* @brief Definition of the mk_call_createEvent function.
* @date August 26, 2020
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_createEvent ( T_mkSVCObject* p_mkObject )
{
   T_mkEvent* l_event = K_MK_NULL;

   /* Retrieve the characteristics of the event */
   uint32_t l_type = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_TYPE ];
   uint32_t l_areaType = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_AREA_TYPE ];
   uint32_t l_flag = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_PARAM_OBJECT ];

   /* Retrieve the execution level of the current task */
   uint32_t l_right = _mk_scheduler_privileged ( );

   p_mkObject->result = K_MK_OK;

   /* If a non-privileged task attempts to create a protected event field */
   if ( ( l_right == K_MK_MODE_THREAD ) && ( ( l_areaType & K_MK_AREA_PROTECTED ) == K_MK_AREA_PROTECTED ) )
   {
      /* Trigger the routine handling the rights errors */
      mk_handler_rightFault ( );

      p_mkObject->result = K_MK_ERROR_RIGHT;
   }

   else
   {
      /* If the input parameters are valid */
      if ( ( l_type == K_MK_ID_EVENT_SINGLE ) || ( l_type == K_MK_ID_EVENT_MULTI ) )
      {
         /* Allocate an event field in the privileged space */
         l_event = mk_pool_alloc ( &g_mkEventPool.pool, K_MK_POOL_CLEAR );

         /* If no error occurred */
         if ( l_event != K_MK_NULL )
         {
            /* Initialize the attributes of the event */
            l_event->type = l_type | ( l_areaType & K_MK_AREA_PROTECTED );
            l_event->bypass = K_MK_EVENT_BYPASS;
            l_event->flag = l_flag & ( ~K_MK_EVENT_MASK );
            l_event->pendingList.current = K_MK_NULL;
            l_event->createByAddr = g_mkScheduler.currentTask->owner;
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
   }

   /* Write the result */
   p_mkObject->handle = ( T_mkAddr ) l_event;

   return;
}