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
* @file mk_sync_types.h
* @brief Declaration of the types dedicated to synchronization objects.
* @date July 21, 2018
*
*/

#ifndef MK_SYNC_TYPES_H
#define MK_SYNC_TYPES_H

/**
 * @enum T_mkTaskSync
 * @brief Declaration of the enumeration T_mkTaskSync.
 */

typedef enum T_mkTaskSync
{
   K_MK_ID_MASK = 1,                   /*!< This code contains the synchronization mask. */

   /* Warning: set bit "0" to logic level "1" only */
   /* if the list of blocked tasks must be fully traversed. */

   K_MK_ID_NO = 0,                     /*!< This code indicates that the synchronization object has no type. */
   K_MK_ID_MUTEX = 2,                  /*!< This code indicates that the synchronization object is a mutex. */
   K_MK_ID_SEMAPHORE = 4,              /*!< This code indicates that the synchronization object is a semaphore. */
   K_MK_ID_MAIL = 8,                   /*!< This code indicates that the synchronization object is a mailbox. */
   K_MK_ID_POOL = 16,                  /*!< This code indicates that the synchronization object is a dynamic allocation manager. */
   K_MK_ID_EVENT_SINGLE = 32,          /*!< This code indicates that the synchronization object is an event field of type SINGLE. */
   K_MK_ID_EVENT_MULTI = 65,           /*!< This code indicates that the synchronization object is an event field of type MULTI. */
   K_MK_ID_CALLBACK_HANDLER = 128,     /*!< This code indicates that the synchronization object is a callback function handler. */
   K_MK_ID_CALLBACK_FUNCTION = 256     /*!< This code indicates that the synchronization object is a callback function. */
} T_mkTaskSync;

/**
 * @enum T_mkAreaType
 * @brief Declaration of the enumeration T_mkAreaType.
 */

typedef enum T_mkAreaType
{
   K_MK_AREA_UNPROTECTED = 0,          /*!< This code indicates that the object is not protected. */
   K_MK_AREA_PROTECTED = 65536,        /*!< This code indicates that the object is protected. */

   K_MK_AREA_CACHEABLE = 0,            /*!< This code indicates that the object is not located in the DMA memory. */
   K_MK_AREA_DMA = 65536               /*!< This code indicates that the object is located in the DMA memory. */
} T_mkAreaType;

/**
 * @typedef T_mkSyncFunction
 * @brief Declaration of the type T_mkSyncFunction.
 */

typedef uint32_t ( *T_mkSyncFunction ) ( T_mkAddr, T_mkAddr, T_mkAddr, T_mkAddr, uint32_t );

/**
 *
 */

#endif