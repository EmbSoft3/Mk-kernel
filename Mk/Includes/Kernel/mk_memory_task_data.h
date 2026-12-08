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
* @file mk_memory_task_data.h
* @brief Declaration of the data dedicated to dynamic allocation managers.
* @date June 16, 2018
*
*/

#ifndef MK_MEMORY_TASK_DATA_H
#define MK_MEMORY_TASK_DATA_H

/**
 * @fn T_mkTaskPool g_mkTaskPool;
 * @brief Declaration of the memory manager containing the kernel tasks.
 *
 */

extern T_mkTaskPool g_mkTaskPool ;

/**
 * @fn T_mkAreaPool g_mkAreaPool;
 * @brief Declaration of the memory manager containing the kernel dynamic allocation managers.
 *
 */

extern T_mkAreaPool g_mkAreaPool ;

/**
 * @fn T_mkMailPool g_mkMailPool;
 * @brief Declaration of the memory manager containing the kernel mailboxes.
 *
 */

extern T_mkMailPool g_mkMailPool ;

/**
 * @fn T_mkMailItemPool g_mkMailItemPool;
 * @brief Declaration of the memory manager containing the items of a mailbox.
 *
 */

extern T_mkMailItemPool g_mkMailItemPool ;

/**
 * @fn T_mkEventPool g_mkEventPool;
 * @brief Declaration of the memory manager containing the kernel event fields.
 *
 */

extern T_mkEventPool g_mkEventPool ;

/**
 * @fn T_mkMutexPool g_mkMutexPool;
 * @brief Declaration of the memory manager containing the kernel mutexes.
 *
 */

extern T_mkMutexPool g_mkMutexPool ;

/**
 * @fn T_mkSemaphorePool g_mkSemaphorePool;
 * @brief Declaration of the memory manager containing the kernel semaphores.
 *
 */

extern T_mkSemaphorePool g_mkSemaphorePool ;

/**
 * @fn T_mkCallbackFunctionPool g_mkCallbackFunctionPool;
 * @brief Declaration of the memory manager containing the kernel callback functions.
 *
 */

extern T_mkCallbackFunctionPool g_mkCallbackFunctionPool ;

/**
 * @fn T_mkCallbackHandlerPool g_mkCallbackHandlerPool;
 * @brief Declaration of the memory manager containing the kernel callback handlers.
 *
 */

extern T_mkCallbackHandlerPool g_mkCallbackHandlerPool ;

/**
 *
 */

#endif