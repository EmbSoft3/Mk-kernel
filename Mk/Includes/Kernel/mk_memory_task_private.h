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
* @file mk_memory_task_private.h
* @brief Declaration of the private functions dedicated to dynamic allocation managers.
* @date June 16, 2018
*
*/

#ifndef MK_MEMORY_TASK_PRIVATE_H
#define MK_MEMORY_TASK_PRIVATE_H

/**
 * @fn T_mkCode mk_memory_init ( void );
 * @brief This function initializes all the kernel memory managers.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK           : this code indicates that all the managers have been initialized.
 *         \li \ref K_MK_ERROR_PARAM  : this code indicates that the managers have not been initialized because of an invalid parameter.
 *         \li \ref K_MK_ERROR_MALLOC : this code indicates that the managers have not been initialized because of a dynamic allocation error.
 *         \li \ref K_MK_ERROR_ISR    : this code indicates that the managers have not been initialized because this function is executed in an interrupt vector.
 *
 * @note The errors \ref K_MK_ERROR_PARAM, \ref K_MK_ERROR_MALLOC and \ref K_MK_ERROR_ISR can only be encountered if the kernel is not correctly
 *       configured at compile time.
 *
 */

T_mkCode mk_memory_init ( void );

/**
 *
 */

#endif