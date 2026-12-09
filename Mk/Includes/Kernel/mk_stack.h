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
* @file mk_stack.h
* @brief Declaration of the functions dedicated to stacks.
* @date March 10, 2018
*
*/

#ifndef MK_STACK_H
#define MK_STACK_H

/**
 * @fn T_mkCode mk_stack_create ( T_mkStack* p_mkStack, uint32_t p_mkType, uint32_t* p_mkAddress, uint32_t p_mkSize );
 * @brief This function stores the attributes of a stack in a \ref T_mkStack structure.
 *
 * @param[out] p_mkStack   Address of a structure of type \ref T_mkStack.
 * @param[in]  p_mkType    Type of the stack to allocate. The possible values are the following:
 *                         \li \ref K_MK_TYPE_DEFAULT  : the stack is of non-floating type.
 *                         \li \ref K_MK_TYPE_FLOATING : the stack is of floating type.
 * @param[in]  p_mkAddress Memory address of the stack (32-bit aligned).
 * @param[in]  p_mkSize    Size of the stack (in multiples of 32-bit words).
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the stack attributes have been configured in the \ref T_mkStack structure.
 *         \li \ref K_MK_ERROR_PARAM : the stack attributes have not been configured because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_INIT  : the stack attributes have not been configured because the kernel is not initialized.
 *
 * @note To determine whether the size of a stack is sufficient, this function retrieves the kernel type (floating/non-floating) and compares the value of the
 *       parameter 'p_mkSize' with the following constants:
 *       \li \ref K_MK_STACK_MIN_SIZE_DEFAULT_MODE_DEFAULT_TYPE   : minimum size of a non-floating stack for a non-floating kernel.
 *       \li \ref K_MK_STACK_MIN_SIZE_FLOATING_MODE_DEFAULT_TYPE  : minimum size of a non-floating stack for a floating kernel.
 *       \li \ref K_MK_STACK_MIN_SIZE_FLOATING_MODE_FLOATING_TYPE : minimum size of a floating stack for a floating kernel.
 *
 * @note The Cortex-M7 architecture uses descending stacks. For a given buffer, the start address of the stack is "p_mkAddress + p_mkSize - 1",
 *       and the end address of the stack is "p_mkAddress".
 *
 */

T_mkCode mk_stack_create ( T_mkStack* p_mkStack, uint32_t p_mkType, uint32_t* p_mkAddress, uint32_t p_mkSize );

/**
 *
 */

#endif