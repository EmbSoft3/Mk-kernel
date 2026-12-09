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
* @file mk_scheduler_create.asm
* @brief Definition of the _mk_scheduler_create function.
* @date March 4, 2018
*
*/

#include "mk_svc_constants.h"
#include "mk_scheduler_constants.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

.cpu cortex-m7
.syntax unified

/**
 * @fn T_mkScheduler g_mkScheduler;
 * @brief Declaration of the scheduler.
 */

.global g_mkScheduler

/**
 * @internal
 * @brief
 * @endinternal
 */

.thumb
.thumb_func

.align 4
.global _mk_scheduler_create
_mk_scheduler_create:

    /* Save the return address */
    PUSH { LR }

    /* Retrieve the address of the scheduler */
    LDR R2, =g_mkScheduler

    /* Retrieve the kernel type (floating-point, non-floating-point) */
    ADD R2, R2, #K_MK_SCHEDULER_OFFSET_STATUS_REGISTER
    LDR R2, [ R2 ]

    /* Retrieve and decrement the stack pointer value */
    LDR R3, [ R0 ]
    SUB R3, R3, #K_MK_SVC_OBJECT_FULL_SIZE
    STR R3, [ R0 ]

    /* Store the address of the non-floating-point context initialization function */
    LDR R3, =_mk_scheduler_createDefault

    /* Check if a floating-point context must be initialized */
    ANDS R2, R2, #0x08
    BEQ 1f

    /* Store the address of the floating-point context initialization function */
    LDR R3, =_mk_scheduler_createFloating

    1:
    /* Initialize a new context */
    BLX R3

    /* Restore the return address */
    POP { LR }

    /* Return */
    BX LR

/**
 * @internal
 * @brief
 * @endinternal
 */

.thumb
.thumb_func

.align 4
.global _mk_scheduler_createDefault
_mk_scheduler_createDefault:

    /* Retrieve and decrement the stack pointer value */
    LDR R2, [ R0 ]
    SUB R2, R2, #0x40
    STR R2, [ R0 ]

    /* Write the BASEPRI register to the stack */
    MOV R3, #0x00
    STR R3, [ R2, #0x0 ]

    /* Write the PSR register to the stack */
    MOV R1, #0x01000000
    STR R1, [ R2, #0x40 ]

    /* Write the PC register to the stack */
    LDR R1, [ R0, #0x10 ]
    STR R1, [ R2, #0x3C ]

    /* Write the LR register to the stack */
    /* Return to Thread mode, no floating-point register stacking */
    /* Select the process stack pointer PSP (0xFFFFFFFD) */
    LDR R1, =0xFFFFFFFD
    STR R1, [ R2, #0x38 ]

    /* Write the context to the stack */
    /* R12 = 0, R3-R1 = 0 */
    STR R3, [ R2, #0x34 ]
    STR R3, [ R2, #0x30 ]
    STR R3, [ R2, #0x2C ]
    STR R3, [ R2, #0x28 ]

    /* R0 */
    LDR R1, [ R0, #0x14 ]
    STR R1, [ R2, #0x24 ]

    /* R11 - R4 */
    STR R3, [ R2, #0x20 ]
    STR R3, [ R2, #0x1C ]
    STR R3, [ R2, #0x18 ]
    STR R3, [ R2, #0x14 ]
    STR R3, [ R2, #0x10 ]
    STR R3, [ R2, #0x0C ]
    STR R3, [ R2, #0x08 ]
    STR R3, [ R2, #0x04 ]

    /* Return */
    BX LR

/**
 * @internal
 * @brief
 * @endinternal
 */

.thumb
.thumb_func

.align 4
.global _mk_scheduler_createFloating
_mk_scheduler_createFloating:

    /* Save the task type */
    PUSH { R1 }

    /* Retrieve and decrement the stack pointer value */
    LDR R2, [ R0 ]
    SUB R2, R2, #0x88
    STR R2, [ R0 ]

    /* Write the BASEPRI register to the stack */
    MOV R3, #0x00
    STR R3, [ R2, #0x0 ]

    /* Write the reserved register */
    STR R3, [ R2, #0x88 ]

    /* Write the FPSCR register to the stack */
    STR R3, [ R2, #0x84 ]

    /* Write the S15-S0 registers to the stack */
    STR R3, [ R2, #0x80 ]
    STR R3, [ R2, #0x7C ]
    STR R3, [ R2, #0x78 ]
    STR R3, [ R2, #0x74 ]
    STR R3, [ R2, #0x70 ]
    STR R3, [ R2, #0x6C ]
    STR R3, [ R2, #0x68 ]
    STR R3, [ R2, #0x64 ]
    STR R3, [ R2, #0x60 ]
    STR R3, [ R2, #0x5C ]
    STR R3, [ R2, #0x58 ]
    STR R3, [ R2, #0x54 ]
    STR R3, [ R2, #0x50 ]
    STR R3, [ R2, #0x4C ]
    STR R3, [ R2, #0x48 ]
    STR R3, [ R2, #0x44 ]

    /* Write the PSR register to the stack */
    MOV R1, #0x01000000
    STR R1, [ R2, #0x40 ]

    /* Write the PC register to the stack */
    LDR R1, [ R0, #0x10 ]
    STR R1, [ R2, #0x3C ]

    /* Write the LR register to the stack */
    /* Return to Thread mode, floating-point registers stacked */
    /* Select the process stack pointer PSP (0xFFFFFFED) */
    LDR R1, =0xFFFFFFED
    STR R1, [ R2, #0x38 ]

    /* Write the R0 to R12 registers */
    /* R12 = 0, R3-R1 = 0 */
    STR R3, [ R2, #0x34 ]
    STR R3, [ R2, #0x30 ]
    STR R3, [ R2, #0x2C ]
    STR R3, [ R2, #0x28 ]

    /* R0 */
    LDR R1, [ R0, #0x14 ]
    STR R1, [ R2, #0x24 ]

    /* R11 - R4 */
    STR R3, [ R2, #0x20 ]
    STR R3, [ R2, #0x1C ]
    STR R3, [ R2, #0x18 ]
    STR R3, [ R2, #0x14 ]
    STR R3, [ R2, #0x10 ]
    STR R3, [ R2, #0x0C ]
    STR R3, [ R2, #0x08 ]
    STR R3, [ R2, #0x04 ]

    /* Restore the task type */
    POP { R1 }

    /* Check if the task is floating-point */
    ANDS R1, R1, #0x02
    BEQ 1f

    /* Update the stack pointer */
    SUB R2, R2, #0x40
    STR R2, [ R0 ]

    /* Write the floating-point registers S31-S16 */
    STR R3, [ R2, #0x3C ]
    STR R3, [ R2, #0x38 ]
    STR R3, [ R2, #0x34 ]
    STR R3, [ R2, #0x30 ]
    STR R3, [ R2, #0x2C ]
    STR R3, [ R2, #0x28 ]
    STR R3, [ R2, #0x24 ]
    STR R3, [ R2, #0x20 ]
    STR R3, [ R2, #0x1C ]
    STR R3, [ R2, #0x18 ]
    STR R3, [ R2, #0x14 ]
    STR R3, [ R2, #0x10 ]
    STR R3, [ R2, #0x0C ]
    STR R3, [ R2, #0x08 ]
    STR R3, [ R2, #0x04 ]
    STR R3, [ R2, #0x00 ]

    1:
    /* Return */
    BX LR