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
* @file mk_task_types.h
* @brief Declaration of the types dedicated to tasks.
* @date March 4, 2018
*
*/

#ifndef MK_TASK_TYPES_H
#define MK_TASK_TYPES_H

/**
 * @typedef T_mkAddress
 * @brief Declaration of the type T_mkAddress.
 */

typedef void ( *T_mkAddress ) ( T_mkAddr );

/**
 * @enum T_mkTaskListIndex
 * @brief Declaration of the type T_mkTaskListIndex.
 */

typedef enum T_mkTaskListIndex
{
   K_MK_LIST_TASK = 0,                                   /*!< This code is the index of the linked list containing the tasks of the same priority that are ready to be executed. */
   K_MK_LIST_SYNC = 1                                    /*!< This code is the index of the linked list containing the tasks blocked on the same synchronization object. */
} T_mkTaskListIndex;

/**
 * @enum T_mkTaskType
 * @brief Declaration of the type T_mkTaskType.
 */

typedef enum T_mkTaskType
{
   K_MK_TYPE_DEFAULT = 0,                                /*!< This code indicates that the task is of non-floating, unprivileged type. */
   K_MK_TYPE_PRIVILEGED = 1,                             /*!< This code indicates that the task is of non-floating, privileged type. */
   K_MK_TYPE_FLOATING = 2,                               /*!< This code indicates that the task is of floating, unprivileged type. */
   K_MK_TYPE_FLOATING_PRIVILEGED = 3,                    /*!< This code indicates that the task is of floating, privileged type. */
   K_MK_TYPE_DYNAMIC = 4                                 /*!< This code indicates that the stack assigned to the task must be dynamically allocated. */
} T_mkTaskType;

/**
 * @enum T_mkTaskState
 * @brief Declaration of the type T_mkTaskState.
 */

typedef enum T_mkTaskState
{
   K_MK_STATE_NO = 0,                                    /*!< This code indicates that the task is in no state. */
   K_MK_STATE_READY = 1,                                 /*!< This code indicates that the task is in the ready-to-run state. */
   K_MK_STATE_DELAYED = 2,                               /*!< This code indicates that the task is in the delayed state. */
   K_MK_STATE_READY_DELAYED = 3,                         /*!< This code indicates that the task is in the ready-to-run or delayed state. */
   K_MK_STATE_SUSPENDED = 4,                             /*!< This code indicates that the task is in the suspended state. */
   K_MK_STATE_READY_DELAYED_SUSPENDED = 7,               /*!< This code indicates that the task is in the ready, delayed or suspended state. */
   K_MK_STATE_BLOCKED = 8,                               /*!< This code indicates that the task is in the blocked state. */
   K_MK_STATE_DELAYED_BLOCKED = 10,                      /*!< This code indicates that the task is in the blocked and delayed state. */
   K_MK_STATE_DELETED = 16                               /*!< This code indicates that the task is in the deleted state. */
} T_mkTaskState;

/**
 * @struct T_mkTaskAttribute
 * @brief Declaration of the type T_mkTaskAttribute.
 */

typedef enum T_mkTaskAttribute
{
   K_MK_ID = 0,                                          /*!< This code contains the offset of the "identifier" field of a task control block. */
   K_MK_TYPE = 1,                                        /*!< This code contains the offset of the "type" field of a task control block. */
   K_MK_STATE = 2,                                       /*!< This code contains the offset of the "state" field of a task control block. */
   K_MK_PRIORITY = 3,                                    /*!< This code contains the offset of the "priority" field of a task control block. */
   K_MK_CURRENT_PRIORITY = 4                             /*!< This code contains the offset of the "currentPriority" field of a task control block. */
} T_mkTaskAttribute;

/**
 * @struct T_mkStack
 * @brief Declaration of the structure T_mkStack.
 */

typedef struct T_mkStack T_mkStack;
struct T_mkStack
{
   uint32_t* top;                                        /*!< This member contains the address of the stack pointer. */
   uint32_t* base;                                       /*!< This member contains the base address of the stack. */
   uint32_t* end;                                        /*!< This member contains the end address of the stack. */
   uint32_t  size;                                       /*!< This member contains the size of the stack. */
};

/**
 * @struct T_mkAttribute
 * @brief Declaration of the structure T_mkAttribute.
 */

typedef struct T_mkAttribute T_mkAttribute;
struct T_mkAttribute
{
   uint32_t identifier;                                  /*!< This member contains the identifier of the task. */
   uint32_t type;                                        /*!< This member contains the type of the task. */
   uint32_t state;                                       /*!< This member contains the state of the task. */
   uint32_t priority;                                    /*!< This member contains the base priority of the task. */
   uint32_t currentPriority;                             /*!< This member contains the current priority of the task. */
};

/**
 * @struct T_mkFunction
 * @brief Declaration of the structure T_mkFunction.
 */

typedef struct T_mkFunction T_mkFunction;
struct T_mkFunction
{
   T_mkAddress address;                                  /*!< This member contains the address of the entry point of the task. */
   T_mkAddr argument;                                    /*!< This member contains the argument of the task. */
};

/**
 * @struct T_mkTick
 * @brief Declaration of the structure T_mkTick.
 */

typedef struct T_mkTick T_mkTick;
struct T_mkTick
{
   uint32_t timeout;                                     /*!< This member contains the timeout of the delay. */
   uint32_t count;                                       /*!< This member contains the duration of the delay. */
   uint32_t refTime;                                     /*!< This member contains the value of the reference tick of the delay. */
};

/**
 * @struct T_mkSynchro
 * @brief Declaration of the structure T_mkSynchro.
 */

typedef struct T_mkSynchro T_mkSynchro;
struct T_mkSynchro
{
   T_mkAddr object;                                      /*!< This member contains the address of the last synchronization object manipulated by the task. */
   T_mkAddr mutex;                                       /*!< This member contains the address of the last mutex manipulated by the task. Its purpose is to forbid the nesting of mutexes. */
   T_mkAddr message;                                     /*!< This member contains the address of the last message manipulated by the task (mailbox). */
   uint32_t event;                                       /*!< This member contains the address of the last event field manipulated by the task. */
};

/**
 * @struct T_mkTaskCtrlBlock
 * @brief Declaration of the structure T_mkTaskCtrlBlock.
 */

typedef struct T_mkTaskCtrlBlock T_mkTaskCtrlBlock;
struct T_mkTaskCtrlBlock
{
   uint32_t id;                                          /*!< This member contains the identifier of the task. */
   uint32_t type;                                        /*!< This member contains the type of the task. */
   uint32_t priority;                                    /*!< This member contains the priority of the task. */
   T_mkAddr owner;                                       /*!< This member contains the owner of the task (any address, left at the user's disposal). */
};

/**
 * @struct T_mkTaskLoad
 * @brief Declaration of the structure T_mkTaskLoad.
 */

typedef struct T_mkTaskLoad T_mkTaskLoad;
struct T_mkTaskLoad
{
   uint32_t lastValue;                                   /*!< This member contains the value of the CPU load computed during the last cycle (at the user's disposal). */
   uint32_t value;                                       /*!< This member contains the value of the CPU load currently being computed. */
};

/**
 * @struct T_mkTask
 * @brief Declaration of the structure T_mkTask.
 *
 */

typedef volatile struct T_mkTask T_mkTask;
struct T_mkTask
{
   T_mkStack stack;                                      /*!< This member contains the attributes of the stack. */
   T_mkFunction function;                                /*!< This member contains the start address and the argument of the task. */
   T_mkAttribute attribute;                              /*!< This member contains the attributes of the task. */
   T_mkTask* next[2];                                    /*!< These members are used to chain the tasks in the scheduler lists. */
   T_mkTask* previous[2];                                /*!< These members are used to chain the tasks in the scheduler lists. */
   T_mkTaskLoad load;                                    /*!< This member contains the CPU load of the task. */
   T_mkTick tick;                                        /*!< This member contains the attributes of the task during a delay. */
   T_mkSynchro synchro;                                  /*!< This member contains the synchronization attributes of the task. */
   T_mkPool* pool;                                       /*!< This member contains the address of the pool that was used to dynamically allocate the stack. */
   T_mkAddr svc;                                         /*!< This member contains the address of an SVC handler. */
   T_mkAddr owner;                                       /*!< This member contains the address of the owner of the task. */
};

/**
 * @typedef T_mkPoolTakeSyncFunction
 * @brief Declaration of the type T_mkPoolTakeSyncFunction.
 */

typedef uint32_t ( *T_mkPoolTakeSyncFunction ) ( T_mkTask*, T_mkPool*, T_mkAddr, T_mkAddr*, uint32_t );

/**
 * @typedef T_mkPoolReleaseSyncFunction
 * @brief Declaration of the type T_mkPoolReleaseSyncFunction.
 */

typedef uint32_t ( *T_mkPoolReleaseSyncFunction ) ( T_mkTask*, T_mkPool*, T_mkAddr, T_mkAddr, uint32_t );

/**
 *
 */

#endif