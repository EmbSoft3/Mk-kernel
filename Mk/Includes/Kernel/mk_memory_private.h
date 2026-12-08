/**
*
* @copyright Copyright (C) 2024-2026 RENARD Mathieu. All rights reserved.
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
* @file mk_memory_private.h
* @brief Declaration of the private memory management functions.
* @date February 15, 2024
*
*/

#ifndef MK_MEMORY_PRIVATE_H
#define MK_MEMORY_PRIVATE_H

/**
 * @fn uint32_t _mk_memory_isPrivilegedArea ( T_mkAddr p_mkHandle );
 * @brief This function checks whether a memory address is in a privileged space or not.
 * @param[in] p_mkHandle A 32-bit address.
 *
 * @return This function returns one of the following values:
 *         \li The value \ref K_MK_AREA_UNPROTECTED if the instance is located in the unprivileged space.
 *         \li The value \ref K_MK_AREA_PROTECTED if the instance is located in the privileged space.
 *
 */

uint32_t _mk_memory_isPrivilegedArea ( T_mkAddr p_mkHandle );

/**
 *
 */

#endif