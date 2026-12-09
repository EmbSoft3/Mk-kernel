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
* @file mk_svc_private.h
* @brief Declaration of the private functions dedicated to SVC handlers.
* @date May 10, 2018
*
*/

#ifndef MK_SVC_PRIVATE_H
#define MK_SVC_PRIVATE_H

/**
 * @fn void _mk_svc_call ( void );
 * @brief This function triggers an SVC system call.\n
 * @note If the system call is made from an interrupt vector, the system call is placed in the pending queue (the
 *       SVC_PEND bit is set to logic level 1). Otherwise, the SVC interrupt is triggered.
 *
 * @return Not applicable. 
 */

void _mk_svc_call ( void );

/**
 * @fn T_mkSVCObject* mk_svc_set ( T_mkSVCObject* p_mkObject );
 * @brief This function copies the attributes of the SVC handler passed as a parameter into:\n
 *        \li the SVC handler of the current task if this function is not executed from an interrupt vector.
 *        \li the SVC handler \ref g_mkSVCObject if this function is executed from an interrupt vector.
 * @param[in] p_mkObject Address of an SVC handler of type \ref T_mkSVCObject.
 *
 * @return This function returns a pointer to the SVC object to use.
 *
 */

T_mkSVCObject* mk_svc_set ( T_mkSVCObject* p_mkObject );

/**
 * @fn uint32_t mk_svc_available ( T_mkSVCObject** p_mkSVCObject );
 * @brief This function returns the address of an SVC handler.
 * @param[out] p_mkSVCObject Address of an SVC handler of type \ref T_mkSVCObject.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_SVC_FILLED : the SVC handler available in the parameter is valid.
 *         \li \ref K_MK_SVC_EMPTY  : the SVC handler available in the parameter is not valid.
 */

uint32_t mk_svc_available ( T_mkSVCObject** p_mkSVCObject );

/**
 *
 */

#endif