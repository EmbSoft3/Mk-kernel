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
* @file mk_pool_private.h
* @brief Declaration of the private functions dedicated to fixed-size dynamic allocation.
* @date July 22, 2018
*
*/

#ifndef MK_POOL_PRIVATE_H
#define MK_POOL_PRIVATE_H

/**
 * @fn T_mkCode mk_pool_init ( T_mkPoolArea* p_mkArea, T_mkPool* p_mkPool, uint32_t p_mkAreaType, uint32_t p_mkSize, uint32_t p_mkCount );
 * @brief This function initializes a pool.

 * @param[in]  p_mkArea     Address of a structure of type \ref T_mkPoolArea.
 * @param[out] p_mkPool     Address of a structure of type \ref T_mkPool.
 * @param[in]  p_mkAreaType Type of the memory area \ref T_mkPool. The following constants can be used:
 *                          \li \ref K_MK_AREA_PROTECTED   : the pool is protected from unprivileged system calls.
 *                          \li \ref K_MK_AREA_UNPROTECTED : the pool is not protected from unprivileged system calls.
 * @param[in]  p_mkSize     Size of the memory blocks. The size is expressed in multiples of 32-bit words.
 * @param[in]  p_mkCount    Number of memory blocks.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK           : the pool has been initialized.
 *         \li \ref K_MK_ERROR_PARAM  : the pool has not been initialized because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_MALLOC : the pool has not been initialized because the size of the memory area defined by the \ref T_mkPoolArea structure is insufficient.
 *
 * @note The memory reserved by this function from the \ref T_mkPoolArea structure cannot be deallocated.
 *
 */

T_mkCode mk_pool_init ( T_mkPoolArea* p_mkArea, T_mkPool* p_mkPool, uint32_t p_mkAreaType, uint32_t p_mkSize, uint32_t p_mkCount );

/**
 * @fn uint32_t mk_pool_take ( T_mkTask* p_mkTask, T_mkPool* p_mkPool, T_mkAddr p_mkUnused1, T_mkAddr* p_mkResult, uint32_t p_mkUnused2 );
 * @brief This function allocates a fixed-size block in a pool.
 *
 * @param[in,out] p_mkTask    Address of the task that wants to allocate a fixed-size block.
 * @param[in,out] p_mkPool    Address of a structure of type \ref T_mkPool.
 * @param[in]     p_mkUnused1 This parameter is not used but exists to preserve the uniformity of the synchronization objects.
 * @param[in,out] p_mkResult  Address of the allocated fixed-size block.
 * @param[in]     p_mkUnused2 This parameter is not used but exists to preserve the uniformity of the synchronization objects.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_SYNC_OK    : the memory block has been allocated.
 *         \li \ref K_MK_SYNC_KO    : the memory block has not been allocated because the pool is empty.
 *         \li \ref K_MK_SYNC_PARAM : the memory block has not been allocated because the pool is corrupted.
 */

uint32_t mk_pool_take ( T_mkTask* p_mkTask, T_mkPool* p_mkPool, T_mkAddr p_mkUnused1, T_mkAddr* p_mkResult, uint32_t p_mkUnused2 );

/**
 * @fn uint32_t mk_pool_release ( T_mkTask* p_mkUnused1, T_mkPool* p_mkPool, T_mkAddr p_mkUnused2, T_mkAddr p_mkAddr, uint32_t p_mkUnused3 );
 * @brief This function deallocates a fixed-size block.
 *
 * @param[in]     p_mkUnused1 This parameter is not used but exists to preserve the uniformity of the synchronization objects.
 * @param[in,out] p_mkPool    Address of a structure of type \ref T_mkPool.
 * @param[in]     p_mkUnused2 This parameter is not used but exists to preserve the uniformity of the synchronization objects.
 * @param[in,out] p_mkAddr    Address of the fixed-size block to deallocate.
 * @param[in]     p_mkUnused3 This parameter is not used but exists to preserve the uniformity of the synchronization objects.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_SYNC_OK    : the memory block has been deallocated.
 *         \li \ref K_MK_SYNC_PARAM : the memory block has not been deallocated because its address is invalid.
 *
 */

uint32_t mk_pool_release ( T_mkTask* p_mkUnused1, T_mkPool* p_mkPool, T_mkAddr p_mkUnused2, T_mkAddr p_mkAddr, uint32_t p_mkUnused3 );

/**
 *
 */

#endif