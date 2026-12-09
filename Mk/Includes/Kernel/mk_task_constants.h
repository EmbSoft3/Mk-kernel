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
* @file mk_task_constants.h
* @brief Declaration of the constants dedicated to tasks.
* @date March 4, 2018
*
*/

#ifndef MK_TASK_CONSTANTS_H
#define MK_TASK_CONSTANTS_H

/**
 * @def K_MK_TASK_ID_MAIN
 * @brief This constant defines the identifier of the main task.\n
 *        It can be modified by the user.
 */

#define K_MK_TASK_ID_MAIN 0xFFFFFFFE

/**
 * @def K_MK_TASK_ID_IDLE
 * @brief This constant defines the identifier of the idle task.\n
 *        It can be modified by the user.
 */

#define K_MK_TASK_ID_IDLE 0xFFFFFFFD

/**
 * @def K_MK_TASK_ID_CALLBACK_PRIVILEGED
 * @brief This constant defines the identifier of the privileged callback task.\n
 *        It can be modified by the user.
 */

#define K_MK_TASK_ID_CALLBACK_PRIVILEGED 0xFFFFFFFC

/**
 * @def K_MK_TASK_ID_CALLBACK_UNPRIVILEGED
 * @brief This constant defines the identifier of the unprivileged callback task.\n
 *        It can be modified by the user.
 */

#define K_MK_TASK_ID_CALLBACK_UNPRIVILEGED 0xFFFFFFFB

/**
 * @def K_MK_TASK_IDLE_STACK_SIZE
 * @brief This constant defines the size of the stack of the idle task.\n
 *        It can be modified by the user.
 */

#define K_MK_TASK_IDLE_STACK_SIZE 0x80

/**
 * @def K_MK_TASK_STACK_PATTERN
 * @brief This constant defines the default pattern written in the stack of a task. \n
 *        It can be modified by the user.
 */

#define K_MK_TASK_STACK_PATTERN 0xAAAAAAAA

/**
 * @def K_MK_TASK_WAIT_FOREVER
 * @brief This constant defines the value used to configure an infinite
 *        delay.
 */

#define K_MK_TASK_WAIT_FOREVER 0xFFFFFFFF

/**
 *
 */

#endif