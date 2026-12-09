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
* @file mk_scheduler_types.h
* @brief Declaration of the types dedicated to the kernel scheduler.
* @date March 5, 2018
*
*/

#ifndef MK_SCHEDULER_TYPES_H
#define MK_SCHEDULER_TYPES_H

/**
 * @struct T_mkStatus
 * @brief Declaration of the structure T_mkStatus.
 */

typedef struct T_mkStatus T_mkStatus;
struct T_mkStatus
{
   unsigned_t initialized:1;                                        /*!< This bit indicates whether the kernel is initialized ("1") or not ("0"). */
   unsigned_t started:1;                                            /*!< This bit indicates whether the kernel is started ("1") or not ("0"). */
   unsigned_t idle:1;                                               /*!< This bit indicates whether the idle task is initialized ("1") or not ("0"). */
   unsigned_t type:1;                                               /*!< This bit indicates whether the kernel is running in floating mode ("1") or not ("0"). */
   unsigned_t locked:1;                                             /*!< This bit indicates whether the current task is locked ("1") or not ("0"). This lock allows a task to run for at least 1 tick during an explicit context switch. */
   unsigned_t isr:1;                                                /*!< This bit indicates whether the system call was made from an interrupt vector ("1") or not ("0"). */
   unsigned_t reserved:26;                                          /*!< These bits are reserved for future use. */
};

/**
 * @struct T_mkLoad
 * @brief Declaration of the structure T_mkLoad.
 */

typedef struct T_mkLoad T_mkLoad;
struct T_mkLoad
{
   uint32_t tickRegister;                                         /*!< This member contains the value of the last system tick stored (g_mkScheduler.tickRegister) during the execution of the function \ref mk_scheduler_load. */
   uint32_t timerRegister;                                        /*!< This member contains the maximum value of the system timer. The value is defined by the user during the execution of the functions \ref mk_start and \ref mk_restart. */
   uint32_t usTickRegister;                                       /*!< This member contains the value of the system timer at the last context switch. */
   uint32_t usTickRegisterSum;                                    /*!< This member contains the time elapsed since the beginning of a computation cycle. */
   uint32_t usTickRegisterLastSum;                                /*!< This member contains the duration of the last computation cycle. */
   uint32_t cycleRegister;                                        /*!< This member contains the number of ticks elapsed in the current computation cycle. It ranges from 0 to \ref K_MK_SCHEDULER_CPU_LOAD_RATE. */
};

/**
 * @struct T_mkScheduler
 * @brief Declaration of the structure T_mkScheduler.
 */

typedef volatile struct T_mkScheduler T_mkScheduler;
struct T_mkScheduler
{
   T_mkTask*  currentTask;                                        /*!< This member contains the address of the task currently running. */
   T_mkList   readyList [ K_MK_SCHEDULER_PRIORITY_NUMBER + 1 ];   /*!< This member contains the linked lists of the tasks ready to run. */
   T_mkList   delayList;                                          /*!< This member contains the list of delayed tasks. */
   T_mkList   suspendList;                                        /*!< This member contains the list of suspended tasks. */
   T_mkStatus statusRegister;                                     /*!< This member contains the scheduler status register. */
   uint32_t   priorityRegister;                                   /*!< This member contains the scheduler priority register. */
   uint32_t   tickRegister;                                       /*!< This member contains the scheduler counting register. */
   uint32_t   taskCounter;                                        /*!< This member contains the number of tasks allocated by the kernel. */
   T_mkLoad   load;                                               /*!< This member contains the attributes used to determine the CPU load of the tasks. */
   T_mkTask   idle;                                               /*!< This member contains the attributes of the idle task. */
   T_mkTask   main;                                               /*!< This member contains the attributes of the main task (not to be confused with the current task). */
};

/**
 * @enum T_mkMode
 * @brief Declaration of the type T_mkMode.
 */

typedef enum T_mkMode
{
   K_MK_MODE_DEFAULT = 0,                                         /*!< This code indicates that the kernel must be initialized in non-floating mode. */
   K_MK_MODE_FLOATING = 1                                         /*!< This code indicates that the kernel must be initialized in floating mode. */
} T_mkMode;

/**
 * @struct T_mkThread
 * @brief Declaration of the type T_mkThread.
 */

typedef enum T_mkThread
{
   K_MK_MODE_HANDLER = 0,                                         /*!< This code indicates that the processor is running in supervisor mode. */
   K_MK_MODE_THREAD = 1                                           /*!< This code indicates that the processor is running in user mode. */
} T_mkThread;

/**
 * @enum T_mkISRStatus
 * @brief Declaration of the type T_mkISRStatus.
 */

typedef enum T_mkISRStatus
{
   K_MK_ISR_NO = 0,                                               /*!< This code indicates that the system call was not made from an interrupt vector. */
   K_MK_ISR_YES = 1                                               /*!< This code indicates that the system call was made from an interrupt vector. */
} T_mkISRStatus;

/**
 *
 */

#endif