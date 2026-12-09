/**
*
* @copyright Copyright (C) 2020-2026 RENARD Mathieu. All rights reserved.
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
* @file mk_callback_constants.h
* @brief Declaration of the constants dedicated to callback handlers.
* @date August 13, 2020
*
*/

#ifndef MK_CALLBACK_CONSTANTS_H
#define MK_CALLBACK_CONSTANTS_H

/**
 * @def K_MK_CALLBACK_STACK_SIZE
 * @brief This constant contains the size of the stack of each 
 *        callback manager.
 */

#define K_MK_CALLBACK_STACK_SIZE 1024

/**
 * @def K_MK_CALLBACK_PRIVILEGED_PRIORITY
 * @brief This constant contains the priority of the privileged
 *        callback handler.
 */

#define K_MK_CALLBACK_PRIVILEGED_PRIORITY 6

/**
 * @def K_MK_CALLBACK_UNPRIVILEGED_PRIORITY
 * @brief This constant contains the priority of the unprivileged
 *        callback handler.
 */

#define K_MK_CALLBACK_UNPRIVILEGED_PRIORITY 6

/**
 *
 */

/**
 * @def K_MK_CALLBACK_MESSAGES_NUMBER
 * @brief This constant contains the number of callback functions that can be
 *        pending execution in the message box.
 * @note This constant can be modified by the user.
 */

#define K_MK_CALLBACK_MESSAGES_NUMBER 8

/**
 * @def K_MK_CALLBACK_MESSAGE_SIZE
 * @brief This constant contains the size in 32-bit words of a callback function.
 *        It includes at least the 4 bytes of the function address and 4 bytes per parameter.
 */

#define K_MK_CALLBACK_MESSAGE_SIZE 7

/**
 * @def K_MK_CALLBACK_MESSAGE_AREA_SIZE
 * @brief This constant contains the size of the buffers dedicated to the
 *        message boxes of each callback manager.
 */

#define K_MK_CALLBACK_MESSAGE_AREA_SIZE ( K_MK_CALLBACK_MESSAGE_SIZE * K_MK_CALLBACK_MESSAGES_NUMBER )

/**
 *
 */

#endif