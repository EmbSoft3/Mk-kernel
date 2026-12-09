/**
*
* @copyright Copyright (C) 2023-2026 RENARD Mathieu. All rights reserved.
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
* @file mk_handler_types.h
* @brief Declaration of the types dedicated to the critical error handlers.
* @date April 2, 2023
*
*/

#ifndef MK_HANDLER_TYPES_H
#define MK_HANDLER_TYPES_H

/**
 * @enum T_mkKernelError
 * @brief Declaration of the T_mkKernelError enumeration.
 */

typedef enum T_mkKernelError
{
   K_MK_ERROR_SYNC1 = 1,                                    /*!< This code indicates that a serious error has occurred. The synchronization object cannot allocate tokens. */
   K_MK_ERROR_SYNC2 = 2,                                    /*!< This code indicates that a serious error has occurred. The synchronization object cannot release tokens. */
   K_MK_ERROR_SYNC3 = 4,                                    /*!< This code indicates that a serious error has occurred. The synchronization object cannot allocate tokens following the previous release of a token. */
   K_MK_ERROR_SYNC4 = 8,                                    /*!< This code indicates that a serious error has occurred. The current task cannot be suspended from an interrupt vector. */
   K_MK_ERROR_TERMINATE = 16,                               /*!< This code indicates that a serious error has occurred. The task destruction has failed. */
   K_MK_ERROR_ALLOC_TASK = 32,                              /*!< This code indicates that a serious error has occurred. The task to be created could not be dynamically allocated. */
   K_MK_ERROR_ALLOC_STACK = 64,                             /*!< This code indicates that a serious error has occurred. The stack of the task being created could not be dynamically allocated. */
   K_MK_ERROR_PRIORITY = 128,                               /*!< This code indicates that a serious error has occurred. The task lists and the priority register are no longer consistent. */
} T_mkKernelError;

/**
 * @typedef T_mkDefaultFaultFunction
 * @brief Creation of the T_mkDefaultFaultFunction type.
 */

typedef void ( *T_mkDefaultFaultFunction ) ( void );

/**
 * @typedef T_mkKernelFaultFunction
 * @brief Creation of the T_mkKernelFaultFunction type.
 */

typedef void ( *T_mkKernelFaultFunction ) ( T_mkKernelError p_mkCode, T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @typedef T_mkCallbackFaultFunction
 * @brief Creation of the T_mkCallbackFaultFunction type.
 */

typedef void ( *T_mkCallbackFaultFunction ) ( T_mkCode p_mkCode );

/**
 * @typedef T_mkHandleFaultFunction
 * @brief Creation of the T_mkHandleFaultFunction type.
 */

typedef void ( *T_mkHandleFaultFunction ) ( T_mkAddr p_mkHandle );


/**
 * @struct T_mkKernelCallback
 * @brief Declaration of the T_mkKernelCallback structure.
 */

typedef struct T_mkKernelCallback T_mkKernelCallback;
struct T_mkKernelCallback
{
   T_mkDefaultFaultFunction nmiFault;                                 /*!< This attribute contains the "nmiFault" callback function.  */
   T_mkDefaultFaultFunction hardFault;                                /*!< This attribute contains the "hardFault" callback function. */
   T_mkDefaultFaultFunction busFault;                                 /*!< This attribute contains the "busFault" callback function. */
   T_mkDefaultFaultFunction memFault;                                 /*!< This attribute contains the "memFault" callback function. */
   T_mkDefaultFaultFunction usageFault;                               /*!< This attribute contains the "usageFault" callback function. */
   T_mkDefaultFaultFunction fpuFault;                                 /*!< This attribute contains the "fpuFault" callback function. */
   T_mkDefaultFaultFunction stackFault;                               /*!< This attribute contains the "stackFault" callback function. */
   T_mkDefaultFaultFunction rightFault;                               /*!< This attribute contains the "rightFault" callback function. */
   T_mkHandleFaultFunction handleFault;                               /*!< This attribute contains the "handleFault" callback function. */
   T_mkKernelFaultFunction kernelFault;                               /*!< This attribute contains the "kernelFault" callback function. */
   T_mkCallbackFaultFunction callbackFault;                           /*!< This attribute contains the "callbackFault" callback function. */
};

/**
 *
 */

#endif