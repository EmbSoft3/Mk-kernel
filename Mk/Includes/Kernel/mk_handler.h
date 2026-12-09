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
* @file mk_handler.h
* @brief Declaration of the public functions dedicated to the critical error handlers.
* @date November 16, 2026
*
*/

#ifndef MK_HANDLER_H
#define MK_HANDLER_H

/**
 * @fn T_mkCode mk_handler_set ( T_mkKernelCallback* p_kernelCallback );
 * @brief This function references the application callback functions in the kernel. It copies the \ref T_mkKernelCallback structure provided by the application
 *        into the \ref g_mkKernelCallback structure.
 *
 * @param[in] p_kernelCallback This parameter contains the address of a structure of type \ref T_mkKernelCallback.
 *
 * @return This function returns one of the following codes:
 *         \li \ref K_MK_OK          : the application callback functions have been referenced.
 *         \li \ref K_MK_ERROR_PARAM : the application callback functions have not been referenced because the parameter is invalid.
 *
 * @note This function must be executed by a privileged task or by the main program.
 * @note This function copies the entire structure. The callback functions referenced during a previous call are therefore overwritten.
 *
 */

T_mkCode mk_handler_set ( T_mkKernelCallback* p_kernelCallback );

/**
 *
 */

#endif