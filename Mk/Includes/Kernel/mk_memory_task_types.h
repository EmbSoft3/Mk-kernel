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
* @file mk_memory_task_types.h
* @brief Declaration of the types dedicated to dynamic allocation managers.
* @date June 16, 2018
*
*/

#ifndef MK_MEMORY_TASK_TYPES_H
#define MK_MEMORY_TASK_TYPES_H

/**
 * @struct T_mkTaskPool
 * @brief Declaration of the structure T_mkTaskPool.
 */

typedef struct T_mkTaskPool T_mkTaskPool;
struct T_mkTaskPool
{
   T_mkPoolArea area;                                                                           /*!< This member contains the memory attributes of the buffer memory pool. */
   T_mkPool pool;                                                                               /*!< This member contains the memory pool used to dynamically allocate tasks. */
   T_mkTask task [ K_MK_SCHEDULER_MAX_NUMBER_OF_TASKS ];                                        /*!< This member contains the memory dedicated to tasks. */
};

/**
 * @struct T_mkAreaPool
 * @brief Declaration of the structure T_mkAreaPool.
 */

typedef struct T_mkAreaPool T_mkAreaPool;
struct T_mkAreaPool
{
   T_mkPoolArea area;                                                                           /*!< This member contains the memory attributes of the buffer memory pool. */
   T_mkPool pool;                                                                               /*!< This member contains the memory pool used to dynamically allocate pools. */
   T_mkPool poolArea [ K_MK_SCHEDULER_MAX_NUMBER_OF_POOLS ];                                    /*!< This member contains the memory dedicated to pools. */
};

/**
 * @struct T_mkMailPool
 * @brief Declaration of the buffer  structure T_mkMailPool.
 */

typedef struct T_mkMailPool T_mkMailPool;
struct T_mkMailPool
{
   T_mkPoolArea area;                                                                           /*!< This member contains the memory attributes of the buffer memory pool. */
   T_mkPool pool;                                                                               /*!< This member contains the memory pool used to dynamically allocate mailboxes. */
   T_mkMail mail [ K_MK_SCHEDULER_MAX_NUMBER_OF_MAILS ];                                        /*!< This member contains the memory dedicated to mailboxes. */
};

/**
 * @struct T_mkMailItemPool
 * @brief Declaration of the buffer  structure T_mkMailItemPool.
 */

typedef struct T_mkMailItemPool T_mkMailItemPool;
struct T_mkMailItemPool
{
   T_mkPoolArea area;                                                                           /*!< This member contains the memory attributes of the buffer memory pool. */
   T_mkPool pool;                                                                               /*!< This member contains the memory pool used to dynamically allocate mailbox items. */
   T_mkMailItem item [ K_MK_SCHEDULER_MAX_NUMBER_OF_ITEMS ];                                    /*!< This member contains the memory dedicated to mailbox items. */
};

/**
 * @struct T_mkEventPool
 * @brief Declaration of the buffer  structure T_mkEventPool.
 */

typedef struct T_mkEventPool T_mkEventPool;
struct T_mkEventPool
{
   T_mkPoolArea area;                                                                           /*!< This member contains the memory attributes of the buffer memory pool. */
   T_mkPool pool;                                                                               /*!< This member contains the memory pool used to dynamically allocate event fields. */
   T_mkEvent event [ K_MK_SCHEDULER_MAX_NUMBER_OF_EVENTS ];                                     /*!< This member contains the memory dedicated to event fields. */
};

/**
 * @struct T_mkMutexPool
 * @brief Declaration of the buffer  structure T_mkMutexPool.
 */

typedef struct T_mkMutexPool T_mkMutexPool;
struct T_mkMutexPool
{
   T_mkPoolArea area;                                                                           /*!< This member contains the memory attributes of the buffer memory pool. */
   T_mkPool pool;                                                                               /*!< This member contains the memory pool used to dynamically allocate mutexes. */
   T_mkMutex mutex [ K_MK_SCHEDULER_MAX_NUMBER_OF_MUTEX ];                                      /*!< This member contains the memory dedicated to mutexes. */
};

/**
 * @struct T_mkSemaphorePool
 * @brief Declaration of the buffer  structure T_mkSemaphorePool.
 */

typedef struct T_mkSemaphorePool T_mkSemaphorePool;
struct T_mkSemaphorePool
{
   T_mkPoolArea area;                                                                           /*!< This member contains the memory attributes of the buffer memory pool. */
   T_mkPool pool;                                                                               /*!< This member contains the memory pool used to dynamically allocate semaphores. */
   T_mkSemaphore semaphore [ K_MK_SCHEDULER_MAX_NUMBER_OF_SEMAPHORES ];                         /*!< This member contains the memory dedicated to semaphores. */
};

/**
 * @struct T_mkCallbackFunctionPool
 * @brief Declaration of the buffer  structure T_mkCallbackFunctionPool.
 */

typedef struct T_mkCallbackFunctionPool T_mkCallbackFunctionPool;
struct T_mkCallbackFunctionPool
{
   T_mkPoolArea area;                                                                           /*!< This member contains the memory attributes of the buffer memory pool. */
   T_mkPool pool;                                                                               /*!< This member contains the memory pool used to dynamically allocate callback functions. */
   T_mkCallback callback [ K_MK_SCHEDULER_MAX_NUMBER_OF_CALLBACK_FUNCTIONS ];                   /*!< This member contains the memory dedicated to callback functions. */
};

/**
 * @struct T_mkCallbackHandlerPool
 * @brief Declaration of the buffer  structure T_mkCallbackHandlerPool.
 */

typedef struct T_mkCallbackHandlerPool T_mkCallbackHandlerPool;
struct T_mkCallbackHandlerPool
{
   T_mkPoolArea area;                                                                           /*!< This member contains the memory attributes of the buffer  memory pool. */
   T_mkPool pool;                                                                               /*!< This member contains the memory pool used to dynamically allocate callback handlers. */
   T_mkCallbackHandler handler [ K_MK_SCHEDULER_MAX_NUMBER_OF_CALLBACK_HANDLERS ];              /*!< This member contains the memory dedicated to callback handlers. */
};

/**
 *
 */

#endif