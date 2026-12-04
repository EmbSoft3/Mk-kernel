/**
*
* @copyright Copyright (C) 2026 RENARD Mathieu. All rights reserved.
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
* @file mk_stack_private.h
* @brief Declaration of the private functions dedicated to stacks.
* @date September 17, 2026
*
*/

#ifndef MK_STACK_PRIVATE_H
#define MK_STACK_PRIVATE_H

/**
 * @fn uint32_t mk_stack_getMinSize ( uint32_t p_mkType );
 * @brief This function returns the minimum size of a stack. \n
 *        To determine the minimum size of a stack, this function retrieves the kernel type
 *        (floating/non-floating) and returns the value of one of the following
 *        constants:
 *        \li \ref K_MK_STACK_MIN_SIZE_DEFAULT_MODE_DEFAULT_TYPE   : minimum size of a non-floating stack for a kernel configured as non-floating.
 *        \li \ref K_MK_STACK_MIN_SIZE_FLOATING_MODE_DEFAULT_TYPE  : minimum size of a non-floating stack for a kernel configured as floating.
 *        \li \ref K_MK_STACK_MIN_SIZE_FLOATING_MODE_FLOATING_TYPE : minimum size of a floating stack for a kernel configured as floating.
 *
 * @param[in] p_mkType Type of the stack to allocate. The following constants can be used:
 *                     \li \ref K_MK_TYPE_DEFAULT  : the stack is of non-floating type.
 *                     \li \ref K_MK_TYPE_FLOATING : the stack is of floating type.
 *
 * @return This function returns the size of the stack in multiples of 32-bit words.
 *
 */

uint32_t mk_stack_getMinSize ( uint32_t p_mkType );

/**
 *
 */

#endif