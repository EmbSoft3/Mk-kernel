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
* @file mk_scheduler_switch.asm
* @brief Definition of the _mk_scheduler_switch function.
* @date March 4, 2018
*
*/

#include "mk_scheduler_constants.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

.cpu cortex-m7
.syntax unified

/**
 * @internal
 * @brief
 * @endinternal
 */

.global g_mkScheduler
.global mk_scheduler_wake
.global mk_scheduler_checkHealth
.global mk_handler_stackFault

/**
 * @internal
 * @brief
 * @endinternal
 */

.thumb
.thumb_func

.align 4
.global _mk_scheduler_switch
_mk_scheduler_switch:

    /* Retrieve the stack pointer value */
    /* R1 = PSP */
    MRS R1, PSP

    /* Enable privileged access */
    /* The sequence below must run at privileged level */
    /* to use the MSR instruction on protected registers */
    MRS R2, CONTROL
    BIC R2, #0x01
    MSR CONTROL, R2

    /* Save registers R3 to R11 on the stack */
    /* Note: a value may be stored in R3 */
    STMDB R1!, { R3-R11 }

    /* Compute the CPU load values */
    PUSH { R1, LR }
    BL mk_scheduler_load
    POP { R1, LR }

    /* Retrieve the scheduler address */
    LDR R0, =g_mkScheduler

    /* Retrieve the address of the currently running task */
    LDR R3, [ R0 ]

    /* Check if the current task uses the floating-point unit */
    LDR R4, [ R3, #0x1C ]
    ANDS R4, R4, #0x02
    BEQ 1f

    /* If the task uses floating-point, save floating-point registers */
    /* S16-S31 */
    VSTMDB R1!, { S16-S31 }

    1:
    /* Retrieve the address of the currently running task */
    LDR R2, [ R0 ]
    /* Check if the current task has not been deleted */
    /* Do not write the task stack pointer if it has been deleted */
    /* to avoid corrupting the pool */
    LDR R2, [ R2, #0x20 ] /* task.attribute.state */
    ANDS R2, R2, #0x10
    BNE 1f

    /* Save the current task stack pointer */
    STR R1, [ R3 ]

    1:
    /* Retrieve the end-of-stack address */
    LDR R4, [ R3, #0x08 ]
    SUB R4, R4, #0x04

    /* Save registers R0 to R3 and LR on the stack */
    STMDB SP!, { R0-R3, LR }

    /* Branch if the current task stack has not overflowed */
    SUBS R4, R4, R1
    BCC 1f

    /* Call the error handler */
    BL mk_handler_stackFault

    1:
    /* Check internal kernel data integrity */
    BL mk_scheduler_checkHealth

    /* Move tasks from the delayed task list to the */
    /* ready task list */
    BL mk_scheduler_wake

    /* Restore registers R0 to R3 and LR */
    LDMIA SP!, { R0-R3, LR }

    /* Retrieve the BASEPRI register value */
    MRS R6, BASEPRI
    /* Configure the BASEPRI register */
    /* This protection ensures consistent current-task configuration when */
    /* the scheduler is preempted by an interrupt performing a system call */
    MOV R7, #K_MK_SCHEDULER_MASK_PRIORITY
    LSL R7, R7, #4
    MSR BASEPRI, R7

    /* Retrieve the priority register value */
    ADD R1, R0, #K_MK_SCHEDULER_OFFSET_PRIORITY_REGISTER
    LDR R1, [ R1 ]

    /* Determine the highest priority */
    MOV R2, #0x20
    CLZ R1, R1
    SUB R1, R2, R1

    /* Determine the address of the list containing the highest-priority tasks */
    ADD R2, R0, #0x04
    ADD R2, R2, R1, LSL #0x02

    /* Determine the address of the task to run and */
    /* update the current task */
    LDR R3, [ R2 ]
    STR R3, [ R0 ]

    /* Restore the previous priority mask */
    MSR BASEPRI, R6

    /* Retrieve the scheduler status register value */
    ADD R4, R0, #K_MK_SCHEDULER_OFFSET_STATUS_REGISTER
    LDR R5, [ R4 ]

    /* Branch if the current task is locked */
    /* Locking ensures the task runs for at least */
    /* one tick */
    ANDS R6, R5, #0x10
    BNE 1f

    /* Determine the address of the next task to run */
    /* and update the list pointer */
    LDR R1, [ R3, #0x2C ]
    STR R1, [ R2 ]

    1:
    /* Clear the lock flag */
    BIC R5, R5, #0x10
    STR R5, [ R4 ]

    /* Retrieve the stack pointer value of the new */
    /* current task */
    LDR R1, [ R3 ]
    LDR R0, [ R0 ]

    /* Configure unprivileged access */
    /*MRS R2, CONTROL
    ORR R2, R2, #0x01*/

    /* Set the base value of the control register */
    /* Unprivileged access, MSP, Floating-Point disabled */
    MOV R2, #0x01

    /* Branch if the current task is unprivileged */
    LDR R4, [ R3, #0x1C ]
    ANDS R3, R4, #0x01
    BEQ 1f

    /* Configure privileged access */
    BIC R2, R2, #0x01

    1:
    /* Branch if the current task does not use floating-point */
    ANDS R3, R4, #0x02
    BEQ 1f

    /* Enable the floating-point context */
    /* Not required - status register */
    /*ORR R2, #0x04*/

    /* Restore floating-point registers S16-S31 */
    VLDMIA R1!, { S16-S31 }

    1:
    /* Restore registers R3 to R11 */
    LDMIA R1!, { R3-R11 }

    /* Update the stack pointer value and refresh */
    /* the PSP register */
    STR R1, [ R0 ]
    MSR PSP, R1

    /* Configure the control register */
    MSR CONTROL, R2

    /* Flush the pipeline */
    DSB
    ISB

    BX LR