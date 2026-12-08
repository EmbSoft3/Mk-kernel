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
* @file mk_memory_constants.h
* @brief Declaration of the constants used to allocate data in the privileged and unprivileged memory areas of the kernel.
* @date June 17, 2018
*
*/

#ifndef MK_MEMORY_CONSTANTS_H
#define MK_MEMORY_CONSTANTS_H

/**
 * @def K_MK_PRIVILEGED_BSS_MEMORY
 * @brief This constant defines the memory area where uninitialized privileged data must be allocated. \n
 *        An unprivileged task cannot access this memory area. \n
 *        The address of this section can be modified in the linker script.
 * @warning Do not initialize with a non-zero value because the section is not loaded from FLASH.
 */

#define K_MK_PRIVILEGED_BSS_MEMORY __attribute__ ((section(".bss"), aligned(4), used))

/**
 * @def K_MK_PRIVILEGED_DATA_MEMORY
 * @brief This constant defines the memory area where initialized privileged data must be allocated. \n
 *        An unprivileged task cannot access this memory area. \n
 *        The address of this section can be modified in the linker script.
 */

#define K_MK_PRIVILEGED_DATA_MEMORY __attribute__ ((section(".data"), aligned(4), used))

/**
 * @def K_MK_PRIVILEGED_RO_MEMORY
 * @brief This constant defines the memory area where privileged data must be allocated. \n
 *        An unprivileged task can access this memory area in read-only mode, a privileged task in read/write mode. \n
 *        The address of this section can be modified in the linker script.
 * @warning Do not initialize with a non-zero value because the section is not loaded from FLASH.
 */

#define K_MK_PRIVILEGED_RO_MEMORY __attribute__ ((section(".mk_privileged_ro_memory"), aligned(4), used))

/**
 * @def K_MK_PRIVILEGED_DMA_MEMORY
 * @brief This constant defines the memory area where privileged DMA data must be allocated. \n
 *        An unprivileged task cannot access this memory area. \n
 *        The address of this section can be modified in the linker script.
 * @warning Do not initialize with a non-zero value because the section is not loaded from FLASH.
 */

#define K_MK_PRIVILEGED_DMA_MEMORY __attribute__ ((section(".mk_privileged_dma_memory"), aligned(4), used))

/**
 * @def K_MK_UNPRIVILEGED_DATA_MEMORY
 * @brief This constant defines the memory area where initialized data must be allocated. \n
 *        An unprivileged task can access this memory area in read/write mode. \n
 *        The address of this section can be modified in the linker script.
 */

#define K_MK_UNPRIVILEGED_DATA_MEMORY __attribute__ ((section(".mk_unprivileged_data_memory"), aligned(4), used))

/**
 * @def K_MK_UNPRIVILEGED_BSS_MEMORY
 * @brief This constant defines the memory area where uninitialized data must be allocated. \n
 *        An unprivileged task can access this memory area in read/write mode. \n
 *        The address of this section can be modified in the linker script.
 * @warning Do not initialize with a non-zero value because the section is not loaded from FLASH.
 */

#define K_MK_UNPRIVILEGED_BSS_MEMORY __attribute__ ((section(".mk_unprivileged_bss_memory"), aligned(4), used))

/**
 *
 */

#endif