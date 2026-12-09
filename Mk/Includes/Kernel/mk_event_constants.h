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
* @file mk_event_constants.h
* @brief Declaration of the constants dedicated to the event fields.
* @date June 24, 2018
*
*/

#ifndef MK_EVENT_CONSTANTS_H
#define MK_EVENT_CONSTANTS_H

/**
 * @def K_MK_EVENT_OR
 * @brief This constant indicates that the event field and the status register
 *        must be compared using an OR operation.
 */

#define K_MK_EVENT_OR 0x00000000

/**
 * @def K_MK_EVENT_AND
 * @brief This constant indicates that the event field and the status register
 *        must be compared using an AND operation.
 */

#define K_MK_EVENT_AND 0x80000000

/**
 * @def K_MK_EVENT_CLEAR
 * @brief This constant indicates that the event field must be reset
 *        when the event(s) expected by the task are set.
 */

#define K_MK_EVENT_CLEAR 0x40000000

/**
 * @def K_MK_EVENT_NO_CLEAR
 * @brief This constant indicates that the event field must not be
 *        reset when the event(s) expected by the task are
 *        set.
 */

#define K_MK_EVENT_NO_CLEAR 0x00000000

/**
 * @def K_MK_EVENT_MASK
 * @brief This constant is a mask defining the position of the control bits
 *        in the event field.
 */

#define K_MK_EVENT_MASK 0xC0000000

/**
 * @def K_MK_EVENT_BYPASS
 * @brief This constant ensures the compatibility of the
 *        synchronization objects.
 */

#define K_MK_EVENT_BYPASS 0x00000001

/**
 *
 */

#endif