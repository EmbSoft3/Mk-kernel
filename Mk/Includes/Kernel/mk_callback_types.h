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
* @file mk_callback_types.h
* @brief Declaration of the types dedicated to the callback handlers.
* @date August 9, 2020
*
*/

#ifndef MK_CALLBACK_TYPES_H
#define MK_CALLBACK_TYPES_H

/**
 * @struct T_mkCallbackFunction
 * @brief Creation of the T_mkCallbackFunction type.
 */

typedef void ( *T_mkCallbackFunction ) ( T_mkAddr p_param1, T_mkAddr p_param2, T_mkAddr p_param3, T_mkAddr p_param4, T_mkAddr p_param5, T_mkAddr p_param6 );             /*!< This type defines the prototype of a callback function. */

/**
 * @struct T_mkCallbackHandler
 * @brief Declaration of the T_mkCallbackHandler structure.
 */

typedef volatile struct T_mkCallbackHandler T_mkCallbackHandler;
struct T_mkCallbackHandler
{
   uint32_t type;                                                          /*!< This member contains the type of the synchronization object (\ref K_MK_ID_CALLBACK_HANDLER). */
   uint32_t identifier;                                                    /*!< This member contains the identifier of the callback handler. */
   T_mkEvent* event;                                                       /*!< This member contains the event field of the callback handler. */
   T_mkMail* mail;                                                         /*!< This member contains the message box of the callback handler. */
   T_mkAddr createByAddr;                                                  /*!< This member contains the address of the creator of the callback handler. */
};

/**
 * @struct T_mkCallback
 * @brief Declaration of the T_mkCallback structure.
 */

typedef volatile struct T_mkCallback T_mkCallback;
struct T_mkCallback
{
   uint32_t type;                                                          /*!< This member contains the type of the synchronization object (\ref K_MK_ID_CALLBACK_FUNCTION). */
   uint32_t identifier;                                                    /*!< This member contains the identifier of the callback function. */
   T_mkAddr addr;                                                          /*!< This member contains the address of the callback function to execute. */
   T_mkCallbackHandler* handler;                                           /*!< This member contains the address of the callback handler of the function. */
   T_mkAddr createByAddr;                                                  /*!< This member contains the address of the creator of the callback function. */
};

/**
 * @struct T_mkCallbackParam
 * @brief Declaration of the T_mkCallbackParam structure.
 */

typedef struct T_mkCallbackParam T_mkCallbackParam;
struct T_mkCallbackParam
{
   T_mkAddr param1;                                                        /*!< This member contains the value of the 1st parameter of a callback function. */
   T_mkAddr param2;                                                        /*!< This member contains the value of the 2nd parameter of a callback function. */
   T_mkAddr param3;                                                        /*!< This member contains the value of the 3rd parameter of a callback function. */
   T_mkAddr param4;                                                        /*!< This member contains the value of the 4th parameter of a callback function. */
   T_mkAddr param5;                                                        /*!< This member contains the value of the 5th parameter of a callback function. */
   T_mkAddr param6;                                                        /*!< This member contains the value of the 6th parameter of a callback function. */
};

/**
 * @struct T_mkCallbackMessage
 * @brief Declaration of the T_mkCallbackMessage structure.
 */

typedef struct T_mkCallbackMessage T_mkCallbackMessage;
struct T_mkCallbackMessage
{
   T_mkCallback* callback;                                                 /*!< This member contains the address of a callback function. */
   T_mkCallbackParam arguments;                                            /*!< This member contains the parameters of the callback function. */
};

/**
 * @struct T_mkCallbackManager
 * @brief Declaration of the T_mkCallbackManager structure.
 */

typedef struct T_mkCallbackManager T_mkCallbackManager;
struct T_mkCallbackManager
{
   T_mkTask* task;                                                         /*!< This member contains the task executing the callback functions. */
   T_mkStack stack;                                                        /*!< This member contains the characteristics of the stack. */
   uint32_t  stackBuf [ K_MK_CALLBACK_STACK_SIZE ];                        /*!< This member contains the stack of the task. */

   T_mkMail* mail;                                                         /*!< This member contains the message box used to execute the callback functions. */
   T_mkPoolArea mailArea;                                                  /*!< This member contains the memory characteristics of the message box. */
   uint32_t  mailBuf  [ K_MK_CALLBACK_MESSAGE_AREA_SIZE ];                 /*!< This member contains the memory of the message box. */
};

/**
 *
 */

#endif