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
* @file mk_event_read.c
* @brief Definition of the mk_event_read function.
* @date June 24, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static uint32_t mk_event_fill ( T_mkTask* p_mkTask, T_mkEvent* p_mkEvent )
{
   uint32_t l_flag = p_mkTask->synchro.event;

   /* Configure the synchronization object */
   p_mkTask->synchro.object = ( T_mkAddr ) p_mkEvent;

   /* If the event field must be reset */
   if ( ( p_mkTask->synchro.event & K_MK_EVENT_CLEAR ) == K_MK_EVENT_CLEAR )
   {
      /* Write the result and reset the flags expected by the task */
      p_mkTask->synchro.event = p_mkEvent->flag;
      p_mkEvent->flag &= ( ~ l_flag );
   }

   else
   {
      /* Write the result */
      p_mkTask->synchro.event = p_mkEvent->flag;
   }

   return ( K_MK_SYNC_OK );
}

/**
 * @internal
 * @brief
 * @endinternal
 */

uint32_t mk_event_read ( T_mkTask* p_mkTask, T_mkEvent* p_mkEvent, uint32_t p_mkUnused1, uint32_t p_mkUnused2, uint32_t p_mkUnused3 )
{
   uint32_t l_result = K_MK_SYNC_KO;

   /* These parameters are present for the compatibility of the synchronization functions */
   ( void ) p_mkUnused1;
   ( void ) p_mkUnused2;
   ( void ) p_mkUnused3;

   /* If an "OR" operation must be performed */
   if ( ( p_mkTask->synchro.event & K_MK_EVENT_AND ) == 0 )
   {
      /* If at least one expected event is set */
      if ( ( p_mkTask->synchro.event & ( ~K_MK_EVENT_MASK ) & p_mkEvent->flag ) > 0 )
      {
         /* Read and reset the event field */
         l_result = mk_event_fill ( p_mkTask, p_mkEvent );
      }

      else
      {
         /* Do nothing */
      }
   }

   /* Otherwise, an "AND" operation must be performed */
   else
   {
      /* If all expected events are set */
      if ( ( p_mkTask->synchro.event & p_mkEvent->flag & ( ~K_MK_EVENT_MASK ) ) == ( p_mkTask->synchro.event & ( ~K_MK_EVENT_MASK ) ) )
      {
         /* Read and reset the event field */
         l_result = mk_event_fill ( p_mkTask, p_mkEvent );
      }

      else
      {
         /* Do nothing */
      }
   }

   return ( l_result );
}
