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
* @file mk_pool_release.c
* @brief Definition of the mk_pool_release function.
* @date July 22, 2018
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

uint32_t mk_pool_release ( T_mkTask* p_mkUnused1, T_mkPool* p_mkPool, T_mkAddr p_mkUnused2, T_mkAddr p_mkAddr, uint32_t p_mkUnused3 )
{
   uint32_t l_result = K_MK_SYNC_OK;
   T_mkCode l_localResult = K_MK_OK;

   /* Save the address of the memory block to free */
   uint32_t* l_next = ( uint32_t* ) p_mkAddr;

   /* These parameters are present for the compatibility of the */
   /* synchronization functions */
   ( void ) p_mkUnused1;
   ( void ) p_mkUnused2;
   ( void ) p_mkUnused3;

   /* Check the validity of the address */
   l_localResult = mk_call_isValidHandle ( p_mkPool->baseAddr, p_mkPool->number, 
      ( p_mkPool->size << 2 ), p_mkAddr );

   /* If the memory to free is not in the pool buffer or if the alignment is incorrect */
   if ( l_localResult != K_MK_OK )
   {
      l_result = K_MK_SYNC_PARAM;
   }

   else
   {
      /* Add the freed element at the head of the list */
      *l_next = ( uint32_t ) ( p_mkPool->current );
      p_mkPool->current = p_mkAddr;
      /* Update the number of available memory blocks in the pool */
      p_mkPool->count = ( uint32_t ) ( p_mkPool->count + 1 );
   }     

   return ( l_result );
}