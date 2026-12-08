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
* @file mk_mail_types.h
* @brief Declaration of the types dedicated to mailboxes.
* @date May 12, 2018
*
*/

#ifndef MK_MAIL_TYPES_H
#define MK_MAIL_TYPES_H

/**
 * @struct T_mkMailItem
 * @brief Declaration of the structure T_mkMailItem.
 */

typedef struct T_mkMailItem T_mkMailItem;
struct T_mkMailItem
{
   T_mkAddr pnt;                       /*!< This member contains the address of the message pointed by the item. */
   T_mkMailItem* next;                 /*!< This member contains the address of the next item of the mailbox. */
   T_mkTask* task;                     /*!< This member contains the address of the task that posted the message. */
};

/**
 * @struct T_mkMailList
 * @brief Declaration of the structure T_mkMailList.
 */

typedef struct T_mkMailList T_mkMailList;
struct T_mkMailList
{
   T_mkMailItem* item;                 /*!< This member contains the address of the first item in a list. */
};

/**
 * @struct T_mkMailSynchro
 * @brief Declaration of the structure T_mkMailSynchro.
 * @warning The position of the first 4 fields cannot be modified.
 */

typedef struct T_mkMailSynchro T_mkMailSynchro;
struct T_mkMailSynchro
{
   uint32_t type;                      /*!< This member contains the type of the synchronization object (\ref K_MK_ID_MAIL). */
   T_mkMailItem* item;                 /*!< This member contains the address of the last item written (poster) or the address of the next item to read (pender). */
   uint32_t  reserved;                 /*!< This member is not used. It is present to preserve the uniformity of the synchronization objects. */
   T_mkList  pendingList;              /*!< This member contains the address of the tasks blocked waiting for a message from the mailbox. */
};

/**
 * @struct T_mkMail
 * @brief Declaration of the structure T_mkMail.
 */

typedef volatile struct T_mkMail T_mkMail;
struct T_mkMail
{
   T_mkMailSynchro poster;             /*!< This member contains the synchronization object managing the writes to the mailbox. */
   T_mkMailSynchro pender;             /*!< This member contains the synchronization object managing the reads from the mailbox. */
   T_mkMailList unused;                /*!< This member contains the items of the mailbox that are available for writing. */
   T_mkAddr createByAddr;              /*!< This member contains the address of the creator of the mailbox. */
   T_mkAddr msgAddr;                   /*!< This member contains the base address of the area containing the messages. */
   uint32_t msgNumber;                 /*!< This member contains the total number of messages in the mailbox. */
   uint32_t msgSize;                   /*!< This member contains the size of the messages of the mailbox. */
};

/**
 * @typedef T_mkMailSyncFunction
 * @brief Declaration of the type T_mkMailSyncFunction.
 */

typedef uint32_t ( *T_mkMailSyncFunction ) ( T_mkTask*, T_mkMailSynchro*, T_mkMail*, T_mkAddr, uint32_t );

/**
 *
 */

#endif