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
* @file mk_stack_constants.h
* @brief Declaration of the constants dedicated to stacks.
* @date July 7, 2018
*
*/

#ifndef MK_STACK_CONSTANTS_H
#define MK_STACK_CONSTANTS_H

/**
 * @def K_MK_STACK_DEFAULT_STACK_PUSH
 * @brief This constant defines the number of 32-bit words pushed onto the stack when
 *        entering a function.\n
 *        This constant can be modified by the user according to the characteristics
 *        of the compiler.
 */

#define K_MK_STACK_DEFAULT_STACK_PUSH 2

/**
 * @def K_MK_STACK_MIN_SIZE_DEFAULT_MODE_DEFAULT_TYPE
 * @brief This constant defines the minimum size of a non-floating stack [in multiples of 32-bit words].
 *        The kernel is initialized in non-floating mode.
 */

#define K_MK_STACK_MIN_SIZE_DEFAULT_MODE_DEFAULT_TYPE   ( 19 + K_MK_STACK_DEFAULT_STACK_PUSH + ( K_MK_SVC_OBJECT_FULL_SIZE >> 2 ) )

/**
 * @def K_MK_STACK_MIN_SIZE_FLOATING_MODE_DEFAULT_TYPE
 * @brief This constant defines the minimum size of a non-floating stack [in multiples of 32-bit words].
 *        The kernel is initialized in floating mode.
 */

#define K_MK_STACK_MIN_SIZE_FLOATING_MODE_DEFAULT_TYPE  ( 37 + K_MK_STACK_DEFAULT_STACK_PUSH + ( K_MK_SVC_OBJECT_FULL_SIZE >> 2 ) )

/**
 * @def K_MK_STACK_MIN_SIZE_FLOATING_MODE_FLOATING_TYPE
 * @brief This constant defines the minimum size of a floating stack [in multiples of 32-bit words].
 *        The kernel is initialized in floating mode.
 */

#define K_MK_STACK_MIN_SIZE_FLOATING_MODE_FLOATING_TYPE ( 53 + K_MK_STACK_DEFAULT_STACK_PUSH + ( K_MK_SVC_OBJECT_FULL_SIZE >> 2 ) )

/**
 *
 */

#endif