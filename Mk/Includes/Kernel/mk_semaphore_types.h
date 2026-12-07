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
* @file mk_semaphore_types.h
* @brief Declaration of the types dedicated to semaphores.
* @date May 6, 2018
*
*/

#ifndef MK_SEMAPHORE_TYPES_H
#define MK_SEMAPHORE_TYPES_H

/**
 * @struct T_mkSemaphore
 * @brief Declaration of the structure T_mkSemaphore.
 * @warning The position of the first 4 fields cannot be modified.
 */

typedef volatile struct T_mkSemaphore T_mkSemaphore;
struct T_mkSemaphore
{
   uint32_t type;          /*!< This member stores the type of the synchronization object (\ref K_MK_ID_SEMAPHORE).  */
   uint32_t token;         /*!< This member stores the number of unavailable tokens in the semaphore. */
   uint32_t tokenNumber;   /*!< This member stores the total number of tokens in the semaphore. */
   T_mkList pendingList;   /*!< This member stores the address of the tasks waiting for the semaphore. */
   T_mkAddr createByAddr;  /*!< This member contains the address of the creator of the semaphore. */
};

/**
 * @typedef T_mkSemaphoreSyncFunction
 * @brief Declaration of the type T_mkSemaphoreSyncFunction.
 */

typedef uint32_t ( *T_mkSemaphoreSyncFunction ) ( T_mkTask*, T_mkSemaphore*, T_mkAddr, T_mkAddr, uint32_t );

/**
 *
 */

#endif