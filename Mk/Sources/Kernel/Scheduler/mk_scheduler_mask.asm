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
* @file _mk_scheduler_mask.asm
* @brief Definition of the _mk_scheduler_mask function.
* @date March 10, 2018
*
*/

.cpu cortex-m7
.syntax unified

/**
 * @internal
 * @brief
 * @endinternal
 */

.thumb
.thumb_func

.align 4
.global _mk_scheduler_mask
_mk_scheduler_mask:

   /* Retrieve the interrupt mask contained in the BASEPRI register */
   MOV R1, R0
   MRS R0, BASEPRI
   LSR R0, R0, #4

   /* Do nothing if the new interrupt mask is lower than */
   /* the interrupt mask contained in the BASEPRI register */
   SUBS R2, R1, R0
   BCC 1f
   LSL R1, R1, #4

   /* Hardware erratum - AT611 */

   /* If an interrupt with a priority high enough to cause preemption */
   /* occurs during execution of the MSR BASEPRI instruction, it may */
   /* still trigger on the immediately following instruction even if */
   /* the new BASEPRI value masks it. */

   /* Place a NOP immediately after MSR BASEPRI so that this one-instruction */
   /* window falls on a harmless instruction before returning. Once the NOP */
   /* completes, all interrupts with a priority lower than or equal to the */
   /* requested mask are effectively masked. */

   /* Refer to Cortex-M7 Software Developers Errata Notice - Product r0p1 - Ticket 837070 */
   
   /* Write the BASEPRI register */
   MSR BASEPRI, R1
   NOP

   1:
   BX LR