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
* @file mk_pool.h
* @brief Declaration of the public functions dedicated to fixed-size dynamic allocation.
* @date March 17, 2018
*
*/

#ifndef MK_POOL_H
#define MK_POOL_H

/**
 * @fn T_mkCode mk_pool_initArea ( T_mkPoolArea* p_mkArea, T_mkAddr p_mkBuf, uint32_t p_mkSize );
 * @brief This function initializes the buffer of a memory pool.
 *
 * @param[out] p_mkArea Address of a structure of type \ref T_mkPoolArea.
 * @param[in]  p_mkBuf  Address of the buffer (32-bit aligned).
 * @param[in]  p_mkSize Size of the buffer (in multiples of 32-bit words).
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the buffer attributes have been initialized in the structure.
 *         \li \ref K_MK_ERROR_PARAM : the attributes of the memory area have not been initialized because at least one parameter is invalid.
 */

T_mkCode mk_pool_initArea ( T_mkPoolArea* p_mkArea, T_mkAddr p_mkBuf, uint32_t p_mkSize );

/**
 * @fn T_mkCode mk_pool_create ( T_mkPoolArea* p_mkArea, T_mkPool** p_mkPool, uint32_t p_mkAreaType, uint32_t p_mkSize, uint32_t p_mkCount );
 * @brief This function creates a memory pool.
 *
 * @param[in,out] p_mkArea     Address of a structure of type \ref T_mkPoolArea.
 * @param[out]    p_mkPool     Address of a pointer of type \ref T_mkPool*.
 * @param[in]     p_mkAreaType Type of the pool. The possible values are the following:
 *                             \li \ref K_MK_AREA_PROTECTED   : the pool is protected, it cannot be manipulated by unprivileged tasks.
 *                             \li \ref K_MK_AREA_UNPROTECTED : the pool is not protected, it can be manipulated by privileged or unprivileged tasks.
 * @param[in]     p_mkSize     Size of the blocks of the pool (in multiples of 32-bit words).
 * @param[in]     p_mkCount    Number of blocks of the pool.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK           : the pool has been created.
 *         \li \ref K_MK_ERROR_PARAM  : the pool has not been created because at least one parameter is invalid or because the size of the memory area p_mkArea is insufficient.
 *         \li \ref K_MK_ERROR_MALLOC : the pool has not been created because the maximum number of pools that can be created has been reached.
 *         \li \ref K_MK_ERROR_ISR    : the pool has not been created because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT  : the pool has not been created because an unprivileged task cannot create a pool located in a privileged buffer or create a protected pool.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The size of the pool buffer is configured with the function \ref mk_pool_initArea. It must be at least equal to p_mkCount x p_mkSize 32-bit words.
 * @note The memory reserved by this function in the \ref T_mkPoolArea structure is never returned, even after the pool is destroyed. It cannot be reused to create a new pool.
 * @note The constant \ref K_MK_SCHEDULER_MAX_NUMBER_OF_POOLS defines the maximum number of pools that can be created.
 *
 */

T_mkCode mk_pool_create ( T_mkPoolArea* p_mkArea, T_mkPool** p_mkPool, uint32_t p_mkAreaType, uint32_t p_mkSize, uint32_t p_mkCount );

/**
 * @fn T_mkAddr mk_pool_available ( T_mkPool* p_mkPool );
 * @brief This function returns the address of the next available block in a pool.
 *
 * @param[in] p_mkPool Address of a structure of type \ref T_mkPool.
 *
 * @return The address of the next fixed-size block, or the value \ref K_MK_NULL if no block is available or the parameter is invalid.
 *
 */

T_mkAddr mk_pool_available ( T_mkPool* p_mkPool );

/**
 * @fn uint32_t mk_pool_count ( T_mkPool* p_mkPool );
 * @brief This function returns the number of available blocks in a pool.
 *
 * @param[in] p_mkPool Address of a structure of type \ref T_mkPool.
 *
 * @return The value 0 if the parameter is invalid, or the number of available blocks in the pool.
 *
 */

uint32_t mk_pool_count ( T_mkPool* p_mkPool );

/**
 * @fn T_mkAddr mk_pool_alloc ( T_mkPool* p_mkPool, uint32_t p_mkClear );
 * @brief This function allocates a memory block in a pool.
 *
 * @param[in] p_mkPool  Address of a structure of type \ref T_mkPool.
 * @param[in] p_mkClear Reset of the allocated memory. The possible values are the following:
 *                      \li \ref K_MK_POOL_CLEAR    : the allocated memory is reset to zero.
 *                      \li \ref K_MK_POOL_NO_CLEAR : the allocated memory is not reset to zero.
 *
 * @return The address of the allocated memory, or the value \ref K_MK_NULL if the allocation failed.
 *
 * @warning This function is not thread safe. For concurrent use, the function \ref mk_pool_allocSafe must be used.
 *
 */

T_mkAddr mk_pool_alloc ( T_mkPool* p_mkPool, uint32_t p_mkClear );

/**
 * @fn T_mkCode mk_pool_free ( T_mkPool* p_mkPool, T_mkAddr p_mkAddr );
 * @brief This function deallocates a memory block.
 *
 * @param[in] p_mkPool Address of a structure of type \ref T_mkPool.
 * @param[in] p_mkAddr Address of the memory to deallocate.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the memory has been deallocated.
 *         \li \ref K_MK_ERROR_PARAM : the memory has not been deallocated because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_RIGHT : the memory has not been deallocated because an unprivileged task cannot manipulate a protected pool.
 *
 * @note The memory must be deallocated in the pool it originates from.
 *
 * @warning This function is not thread safe. For concurrent use, the function \ref mk_pool_freeSafe must be used.
 *
 */

T_mkCode mk_pool_free ( T_mkPool* p_mkPool, T_mkAddr p_mkAddr );

/**
 * @fn T_mkCode mk_pool_allocSafe ( T_mkPool* p_mkPool, T_mkAddr* p_mkAddr, uint32_t p_mkClear, uint32_t p_mkTick );
 * @brief This function allocates a memory block in a pool.
 *
 * @param[in]  p_mkPool  Address of a structure of type \ref T_mkPool.
 * @param[out] p_mkAddr  Address of the allocated memory, or the value \ref K_MK_NULL if the allocation failed.
 * @param[in]  p_mkClear Reset of the allocated memory. The possible values are the following:
 *                       \li \ref K_MK_POOL_CLEAR    : the allocated memory is reset to zero.
 *                       \li \ref K_MK_POOL_NO_CLEAR : the allocated memory is not reset to zero.
 * @param[in]  p_mkTick  Maximum blocking duration of the task. The possible values are the following:
 *                       \li 0x0                : the function returns immediately if no block is available.
 *                       \li 0x1 to 0xFFFFFFFE  : the task is blocked for the specified duration (in multiples of ticks) as long as no block is available.
 *                       \li 0xFFFFFFFF (\ref K_MK_TASK_WAIT_FOREVER) : the task is blocked as long as no block is available.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK               : the memory has been allocated.
 *         \li \ref K_MK_ERROR_PARAM      : the memory has not been allocated because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_MALLOC     : the memory has not been allocated because no block was available within the allotted time.
 *         \li \ref K_MK_ERROR_ISR        : the memory has not been allocated because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT      : the memory has not been allocated because an unprivileged task cannot manipulate a protected pool.
 *         \li \ref K_MK_ERROR_UNEXPECTED : the memory has not been allocated because the pool was destroyed while the task was blocked.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The tasks blocked waiting for a memory block are sorted by priority. If several tasks are waiting for a block to be released, the highest-priority task is woken up first.
 *
 */

T_mkCode mk_pool_allocSafe ( T_mkPool* p_mkPool, T_mkAddr* p_mkAddr, uint32_t p_mkClear, uint32_t p_mkTick );

/**
 * @fn T_mkCode mk_pool_freeSafe ( T_mkPool* p_mkPool, T_mkAddr p_mkAddr );
 * @brief This function deallocates a memory block.
 *
 * @param[in] p_mkPool Address of a structure of type \ref T_mkPool.
 * @param[in] p_mkAddr Address of the memory to deallocate.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the memory has been deallocated.
 *         \li \ref K_MK_ERROR_PARAM : the memory has not been deallocated because at least one parameter is invalid.
 *         \li \ref K_MK_ERROR_ISR   : the memory has not been deallocated because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT : the memory has not been deallocated because an unprivileged task cannot manipulate a protected pool.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The memory must be deallocated in the pool it originates from.
 *
 */

T_mkCode mk_pool_freeSafe ( T_mkPool* p_mkPool, T_mkAddr p_mkAddr );

/**
 * @fn T_mkCode mk_pool_delete ( T_mkPool* p_mkPool );
 * @brief This function destroys a pool.
 *
 * @param[in,out] p_mkPool Address of a structure of type \ref T_mkPool.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the pool has been destroyed.
 *         \li \ref K_MK_ERROR_PARAM : the pool has not been destroyed because the parameter is invalid.
 *         \li \ref K_MK_ERROR_ISR   : the pool has not been destroyed because this function was executed in an interrupt vector.
 *         \li \ref K_MK_ERROR_RIGHT : the pool has not been destroyed because an unprivileged task cannot manipulate a protected pool.
 *
 * @note This function cannot be executed in an interrupt vector.
 * @note The memory reserved in the \ref T_mkPoolArea structure when the pool was created is not returned.
 *
 * @warning When the pool is destroyed, the tasks blocked by the function \ref mk_pool_allocSafe are woken up. They then return the error \ref K_MK_ERROR_UNEXPECTED.
 *
 */

T_mkCode mk_pool_delete ( T_mkPool* p_mkPool );

/**
 *
 */

#endif