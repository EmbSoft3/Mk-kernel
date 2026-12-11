/**
*
* @copyright Copyright (C) 2020-2026 RENARD Mathieu. All rights reserved.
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
* @file mk_call_isValidHandle.c
* @brief Definition of the mk_call_isValidHandle function.
* @date August 26, 2020
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static uint32_t mk_call_modulo ( uint32_t p_value, uint32_t p_modulo )
{
   /* Determine the value of the modulo */
   return ( p_value - ( ( p_value / p_modulo ) * p_modulo ) );
}

/**
 * @internal
 * @brief
 * @endinternal
 */

T_mkCode mk_call_isValidHandle ( T_mkAddr p_mkAreaAddr, uint32_t p_mkHandleNumber, uint32_t p_mkHandleSize, T_mkAddr p_mkHandle )
{
   T_mkCode l_result = K_MK_ERROR_PARAM;
   uint32_t l_modulo;

   /* If the address of the instance is located in the pool */
   if ( ( p_mkHandle >= p_mkAreaAddr ) &&
      ( ( uint8_t* ) p_mkHandle < ( ( uint8_t* ) p_mkAreaAddr + p_mkHandleNumber * p_mkHandleSize ) ) )
   {
      /* Check the alignment of the address */
      l_modulo = mk_call_modulo ( ( uint32_t ) p_mkHandle - ( uint32_t ) p_mkAreaAddr, p_mkHandleSize );

      /* If the address is aligned */
      if ( l_modulo == 0 )
      {
         l_result = K_MK_OK;
      }

      else
      {
         /* Do nothing */
      }
   }

   else
   {
      /* Do nothing */
   }

   /* If the instance is not valid */
   if ( l_result == K_MK_ERROR_PARAM )
   {
      /* Trigger the routine handling invalid instances */
      mk_handler_handleFault ( p_mkHandle );
   }

   else
   {
      /* Do nothing */
   }

   return ( l_result );
}