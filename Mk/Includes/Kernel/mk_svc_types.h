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
* @file mk_svc_types.h
* @brief Declaration of the types dedicated to SVC handlers.
* @date May 10, 2018
*
*/

#ifndef MK_SVC_TYPES_H
#define MK_SVC_TYPES_H

/**
 * @enum T_mkSVCIdentifier
 * @brief Declaration of the type T_mkSVCIdentifier.
 */

typedef enum T_mkSVCIdentifier
{
   K_MK_SYSCALL_CREATE_FIRST_ID = 1000,                     /*!< Base identifier of the system calls related to object creation. */
   K_MK_SYSCALL_CREATE_TASK_FUNCTION = 1000,                /*!< This code is the identifier of the system call used to create a task. */
   K_MK_SYSCALL_CREATE_POOL_FUNCTION = 1001,                /*!< This code is the identifier of the system call used to create a pool. */
   K_MK_SYSCALL_CREATE_MAIL_FUNCTION = 1002,                /*!< This code is the identifier of the system call used to create a mailbox. */
   K_MK_SYSCALL_CREATE_EVENT_FUNCTION = 1003,               /*!< This code is the identifier of the system call used to create an event field. */
   K_MK_SYSCALL_CREATE_MUTEX_FUNCTION = 1004,               /*!< This code is the identifier of the system call used to create a mutex. */
   K_MK_SYSCALL_CREATE_SEMAPHORE_FUNCTION = 1005,           /*!< This code is the identifier of the system call used to create a semaphore. */
   K_MK_SYSCALL_CREATE_CALLBACK_FUNCTION = 1006,            /*!< This code is the identifier of the system call used to create a callback function. */
   K_MK_SYSCALL_CREATE_CALLBACK_HANDLER_FUNCTION = 1007,    /*!< This code is the identifier of the system call used to create a callback handler. */
   K_MK_SYSCALL_CREATE_LAST_ID = 1007,                      /*!< Last identifier of the system calls related to object creation. */

   K_MK_SYSCALL_DELETE_FIRST_ID = 2000,                     /*!< Base identifier of the system calls related to object destruction. */
   K_MK_SYSCALL_DELETE_POOL_FUNCTION = 2000,                /*!< This code is the identifier of the system call used to destroy a pool. */
   K_MK_SYSCALL_DELETE_MAIL_FUNCTION = 2001,                /*!< This code is the identifier of the system call used to destroy a mailbox. */
   K_MK_SYSCALL_DELETE_EVENT_FUNCTION = 2002,               /*!< This code is the identifier of the system call used to destroy an event field. */
   K_MK_SYSCALL_DELETE_MUTEX_FUNCTION = 2003,               /*!< This code is the identifier of the system call used to destroy a mutex. */
   K_MK_SYSCALL_DELETE_SEMAPHORE_FUNCTION = 2004,           /*!< This code is the identifier of the system call used to destroy a semaphore. */
   K_MK_SYSCALL_DELETE_CALLBACK_FUNCTION = 2005,            /*!< This code is the identifier of the system call used to destroy a callback function. */
   K_MK_SYSCALL_DELETE_CALLBACK_HANDLER_FUNCTION = 2006,    /*!< This code is the identifier of the system call used to destroy a callback handler. */
   K_MK_SYSCALL_DELETE_LAST_ID = 2006,                      /*!< Last identifier of the system calls related to object destruction. */

   K_MK_SYSCALL_TASK_FIRST_ID = 3000,                       /*!< Base identifier of the system calls related to tasks. */
   K_MK_SYSCALL_YIELD_FUNCTION = 3000,                      /*!< This code is the identifier of the system call used to trigger a context switch. */
   K_MK_SYSCALL_RESUME_FUNCTION = 3001,                     /*!< This code is the identifier of the system call used to wake up a task after a suspension. */
   K_MK_SYSCALL_SUSPEND_FUNCTION = 3002,                    /*!< This code is the identifier of the system call used to explicitly suspend a task. */
   K_MK_SYSCALL_SLEEP_FUNCTION = 3003,                      /*!< This code is the identifier of the system call used to delay a task. */
   K_MK_SYSCALL_DELAY_FUNCTION = 3004,                      /*!< This code is the identifier of the system call used to delay a task relative to the value of the current tick. */
   K_MK_SYSCALL_PRIORITY_FUNCTION = 3005,                   /*!< This code is the identifier of the system call used to change the priority of a task. */
   K_MK_SYSCALL_TERMINATE_FUNCTION = 3006,                  /*!< This code is the identifier of the system call used to destroy a task. */
   K_MK_SYSCALL_GET_FUNCTION = 3007,                        /*!< This code is the identifier of the system call used to retrieve an attribute of a task. */
   K_MK_SYSCALL_GET_HANDLE_FUNCTION = 3008,                 /*!< This code is the identifier of the system call used to retrieve the instance of a task from its identifier. */
   K_MK_SYSCALL_GET_LOAD_FUNCTION = 3009,                   /*!< This code is the identifier of the system call used to retrieve the CPU load of a task. */
   K_MK_SYSCALL_TASK_LAST_ID = 3009,                        /*!< Last identifier of the system calls related to tasks. */

   K_MK_SYSCALL_SYNCHRO_FIRST_ID = 4000,                    /*!< Base identifier of the system calls related to synchronization. */
   K_MK_SYSCALL_SYNCHRO_MAILBOX_POST_FUNCTION = 4000,       /*!< This code is the identifier of the system call used to synchronize a task (dedicated to the function \ref mk_mail_post). */
   K_MK_SYSCALL_SYNCHRO_MAILBOX_PEND_FUNCTION = 4001,       /*!< This code is the identifier of the system call used to synchronize a task (dedicated to the function \ref mk_mail_pend) */
   K_MK_SYSCALL_SYNCHRO_EVENT_WAIT_FUNCTION = 4002,         /*!< This code is the identifier of the system call used to synchronize a task (dedicated to the function \ref mk_event_wait). */
   K_MK_SYSCALL_SYNCHRO_EVENT_CLEAR_FUNCTION = 4003,        /*!< This code is the identifier of the system call used to synchronize a task (dedicated to the function \ref mk_event_clear). */
   K_MK_SYSCALL_SYNCHRO_MUTEX_TAKE_FUNCTION = 4004,         /*!< This code is the identifier of the system call used to synchronize a task (dedicated to the function \ref mk_mutex_take). */
   K_MK_SYSCALL_SYNCHRO_SEMAPHORE_TAKE_FUNCTION = 4005,     /*!< This code is the identifier of the system call used to synchronize a task (dedicated to the function \ref mk_semaphore_take). */
   K_MK_SYSCALL_SYNCHRO_POOL_ALLOC_FUNCTION = 4006,         /*!< This code is the identifier of the system call used to synchronize a task (dedicated to the function \ref mk_pool_allocSafe). */
   K_MK_SYSCALL_SYNCHRO_LAST_ID = 4006,                     /*!< Last identifier of the system calls related to synchronization. */

   K_MK_SYSCALL_UNBLOCK_FIRST_ID = 5000,                    /*!< Base identifier of the system calls related to desynchronization. */
   K_MK_SYSCALL_UNBLOCK_SEMAPHORE_RELEASE_FUNCTION = 5000,  /*!< This code is the identifier of the system call used to unblock a task (dedicated to the function \ref mk_semaphore_release). */
   K_MK_SYSCALL_UNBLOCK_MUTEX_RELEASE_FUNCTION = 5001,      /*!< This code is the identifier of the system call used to unblock a task (dedicated to the function \ref mk_mutex_release). */
   K_MK_SYSCALL_UNBLOCK_EVENT_SET_FUNCTION = 5002,          /*!< This code is the identifier of the system call used to unblock a task (dedicated to the function \ref mk_event_set). */
   K_MK_SYSCALL_UNBLOCK_POOL_FREE_FUNCTION = 5003,          /*!< This code is the identifier of the system call used to unblock a task (dedicated to the function \ref mk_pool_freeSafe). */
   K_MK_SYSCALL_UNBLOCK_LAST_ID = 5003                      /*!< Last identifier of the system calls related to desynchronization. */
} T_mkSVCIdentifier;

/**
 * @enum T_mkSVCOffset
 * @brief Declaration of the type T_mkSVCOffset.
 */

typedef enum T_mkSVCOffset
{
   K_MK_OFFSET_TASK_CURRENT = 0,                            /*!< This code defines the offset where the address of the current task is stored. */
   K_MK_OFFSET_TICK = 2,                                    /*!< This code defines the offset where the value of the delay tick is stored. */
   K_MK_OFFSET_TIMEOUT = 3,                                 /*!< This code defines the offset where the value of the delay timeout is stored. */

   K_MK_OFFSET_TASK_HANDLE = 1,                             /*!< This code defines the offset where the task pointer that will contain the address of the newly created task is stored. */
   K_MK_OFFSET_ID = 2,                                      /*!< This code defines the offset where the identifier of the task to create is stored. */
   K_MK_OFFSET_PRIORITY = 3,                                /*!< This code defines the offset where the priority of the task to create is stored. */
   K_MK_OFFSET_TYPE = 4,                                    /*!< This code defines the offset where the type of the task to create is stored. */
   K_MK_OFFSET_OWNER = 5,                                   /*!< This code defines the offset where the address of the owner of the task to create is stored. */
   K_MK_OFFSET_FUNCTION = 6,                                /*!< This code defines the offset where the entry point of the task to create is stored. */
   K_MK_OFFSET_ARG = 7,                                     /*!< This code defines the offset where the argument of the task to create is stored. */
   K_MK_OFFSET_STACK_BUF = 8,                               /*!< This code defines the offset where the address of the stack (or the address of the pool) of the task to create is stored. */
   K_MK_OFFSET_STACK_SIZE = 9,                              /*!< This code defines the offset where the size of the stack (static only) of the task to create is stored. */

   K_MK_OFFSET_SYNC_HANDLE = 1,                             /*!< This code defines the offset where the address of a synchronization object (mutex, semaphore, ...) is stored. */
   K_MK_OFFSET_SYNC_FUNCTION = 4,                           /*!< This code defines the offset where the address of the synchronization function is stored. */
   K_MK_OFFSET_UNSYNC_FUNCTION = 5,                         /*!< This code defines the offset where the address of the desynchronization function is stored. */
   K_MK_OFFSET_PARAM_OBJECT = 6,                            /*!< This code defines the offset where the address of the parent synchronization object is stored. */
   K_MK_OFFSET_UNSYNC_HANDLE = 7,                           /*!< This code defines the offset where the address of the synchronization object antagonistic to the manipulated object is stored. */
   K_MK_OFFSET_MESSAGE = 8,                                 /*!< This code defines the offset where the address of the message to be synchronized and/or communicated is stored. */
   K_MK_OFFSET_NEXT_STATE = 9,                              /*!< This code defines the offset where the state of the task following the processing of the system call is stored (\ref K_MK_STATE_READY or \ref K_MK_STATE_SUSPENDED). */

   K_MK_OFFSET_AREA = 2,                                    /*!< This code defines the offset where the address of the memory area in which a kernel object must be allocated is stored. */
   K_MK_OFFSET_AREA_TYPE = 3,                               /*!< This code defines the offset where the type of the memory area in which a kernel object must be allocated is stored. */
   K_MK_OFFSET_CHUNK_SIZE = 4,                              /*!< This code defines the offset where the size of the kernel object to allocate is stored. */
   K_MK_OFFSET_CHUNK_COUNT = 5,                             /*!< This code defines the offset where the number of kernel objects to allocate is stored. */

   K_MK_OFFSET_INITIAL_TOKEN_NUMBER = 4,                    /*!< This code defines the offset where the initial number of tokens of an object of type \ref T_mkSemaphore is stored. */
   K_MK_OFFSET_TOKEN_NUMBER = 5                             /*!< This code defines the offset where the total number of tokens of an object of type \ref T_mkSemaphore is stored. */
} T_mkSVCOffset;

/**
 * @enum T_mkSVCStatus
 * @brief Declaration of the type T_mkSVCStatus.
 */

typedef enum T_mkSVCStatus
{
   K_MK_SVC_EMPTY = 0,                                      /*!< This code indicates that the SVC object is not valid. */
   K_MK_SVC_FILLED = 1                                      /*!< This code indicates that the SVC object is valid. */
} T_mkSVCStatus;

/**
 * @enum T_mkSVCSync
 * @brief Declaration of the type T_mkSVCSync.
 */

typedef enum T_mkSVCSync
{
   K_MK_SYNC_KO = 0,                                        /*!< This code indicates that the result of the synchronization function is KO. */
   K_MK_SYNC_OK = 1,                                        /*!< This code indicates that the result of the synchronization function is OK. */
   K_MK_SYNC_INHIB = 2,                                     /*!< This code indicates that the result of the synchronization function is not important (internal to the kernel). */
   K_MK_SYNC_RIGHT = 3,                                     /*!< This code indicates that the synchronization function was not executed due to a permissions problem. */
   K_MK_SYNC_PARAM = 4                                      /*!< This code indicates that the synchronization function was not executed due to a parameters problem. */
} T_mkSVCSync;

/**
 * @struct T_mkSVCObject
 * @brief Declaration of the structure T_mkSVCObject.
 */

typedef volatile struct T_mkSVCObject T_mkSVCObject;
struct T_mkSVCObject
{
   uint32_t type;                                           /*!< This member contains the type of the system call (see \ref T_mkSVCIdentifier). */
   T_mkAddr data [ K_MK_SVC_OBJECT_SIZE ];                  /*!< This member contains the data of the system call. */
   uint32_t status;                                         /*!< This member contains the status of the system call (\ref T_mkSVCStatus). */
   T_mkCode result;                                         /*!< This member contains the return code of the system call. */
   T_mkAddr handle;                                         /*!< This member contains the address of the return instance of the system call. */
};

/**
 *
 */

#endif