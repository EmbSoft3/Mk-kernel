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
* @file mk_svc_set.c
* @brief 
* @date May 10, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

T_mkSVCObject* mk_svc_set ( T_mkSVCObject* p_mkObject )
{
   T_mkSVCObject* l_result = &g_mkSVCObject;
   /* Retrieve the interrupt status  */
   uint32_t l_isr = mk_scheduler_isr ( );

   /* Update the SVC status */
   p_mkObject->status = K_MK_SVC_FILLED;

   /* If this function is executed from an interrupt vector */
   if ( l_isr != K_MK_ISR_NO )
   {
      /* A non-privileged function cannot execute this code segment */
      /* because it does not have the rights to do so. */
      /* Update the interrupt status */
      g_mkScheduler.statusRegister.isr = 1;

      /* Copy the SVC object into the handler dedicated to interrupts */
      _copy ( ( T_mkAddr ) &g_mkSVCObject, ( T_mkAddr ) p_mkObject, sizeof ( T_mkSVCObject ) );
   }

   else
   {
      /* Copy the SVC object into the handler of the current task */
      /* If the kernel is not started, the current task is the main task */
      _copy ( g_mkScheduler.currentTask->svc, ( T_mkAddr ) p_mkObject, sizeof ( T_mkSVCObject ) );
      l_result = g_mkScheduler.currentTask->svc;
   }

   return ( l_result );
}