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
* @file mk_types.h
* @brief Declaration of the kernel types and error codes.
* @date June 16, 2018
*
*/

#ifndef MK_TYPES_H
#define MK_TYPES_H

/**
 * @typedef T_mkAddr
 * @brief Declaration of the type T_mkAddr.
 */

typedef void ( *T_mkAddr );

/**
 * @enum T_mkCode
 * @brief Declaration of the type T_mkCode.
 */

typedef enum T_mkCode
{
   K_MK_OK = 0,                        /*!< This code indicates that no error was encountered during the execution of a function. */

   K_MK_ERROR_PARAM = 1,               /*!< This code indicates that the execution of the function failed because at least one parameter is invalid. */
   K_MK_ERROR_RIGHT = 2 ,              /*!< This code indicates that the execution of the function failed because the rights granted to the calling task are insufficient. */
   K_MK_ERROR_ISR = 4,                 /*!< This code indicates that the execution of the function failed because it cannot be executed from an interrupt vector. */
   K_MK_ERROR_MALLOC = 8,              /*!< This code indicates that the execution of the function failed due to a dynamic allocation error. */
   K_MK_ERROR_INIT = 16,               /*!< This code indicates that the execution of the function failed because the kernel is not initialized. */
   K_MK_ERROR_NESTED = 32,             /*!< This code indicates that the execution of the function failed due to a nesting error (mutex). */
   K_MK_ERROR_TIMEOUT = 64,            /*!< This code indicates that the execution of the function failed due to a timeout error. */
   K_MK_ERROR_NOT_AVAILABLE = 128,     /*!< This code indicates that the execution of the function failed because the requested object is not available. */
   K_MK_ERROR_COMM = 256,              /*!< This code indicates that the execution of the function failed because a communication error occurred. */
   K_MK_ERROR_UNEXPECTED = 512,        /*!< This code indicates that the execution of the function failed because an unexpected error occurred. */
   K_MK_ERROR_NOT_FOUND = 1024,        /*!< This code indicates that the execution of the function failed because the requested object was not found. */
   K_MK_ERROR_COLLISION = 2048,        /*!< This code indicates that the execution of the function failed because a collision occurred. */
   K_MK_ERROR_ALREADY_EXIST = 4096,    /*!< This code indicates that the execution of the function failed because the object already exists. */
   K_MK_ERROR_FULL = 8192,             /*!< This code indicates that the execution of the function failed because the object is full. */
   K_MK_ERROR_CORRUPTED = 16384,       /*!< This code indicates that the execution of the function failed due to a corruption. */
   K_MK_ERROR_DENIED = 32768,          /*!< This code indicates that the execution of the function failed because the access rights are insufficient. */
   K_MK_ERROR_WRITE_PROTECT = 65536,   /*!< This code indicates that the execution of the function failed because the object is write-protected. */
   K_MK_ERROR_NOT_SUPPORTED = 131072,  /*!< This code indicates that the execution of the function failed because the object is not supported. */
   K_MK_ERROR_UNRESOLVED = 262144      /*!< This code indicates that the execution of the function failed because the symbol resolution could not be performed. */
} T_mkCode;

/**
 * @enum T_mkBool
 * @brief Declaration of the type T_mkBool.
 */

typedef enum T_mkBool
{
   K_MK_FALSE = 0,                     /*!< Definition of the value FALSE. */
   K_MK_TRUE = 1                       /*!< Definition of the value TRUE. */
} T_mkBool;

/**
 *
 */

/**
 * @typedef char8_t
 * @brief Alias of the type "char"
 */

typedef char char8_t;

/**
 * @typedef int8_t
 * @brief Alias of the type "signed char"
 */

typedef signed char int8_t;

/**
 * @typedef int16_t
 * @brief Alias of the type "signed short"
 */

typedef signed short int16_t;

/**
 * @typedef int32_t
 * @brief Alias of the type "signed long"
 */

typedef signed long int32_t;

/**
 * @typedef int64_t
 * @brief Alias of the type "signed long long"
 */

typedef signed long long int64_t;

/**
 * @typedef uint8_t
 * @brief Alias of the type "unsigned char"
 */

typedef unsigned char uint8_t;

/**
 * @typedef uint16_t
 * @brief Alias of the type "unsigned short"
 */

typedef unsigned short uint16_t;

/**
 * @typedef uint32_t
 * @brief Alias of the type "unsigned long"
 */

typedef unsigned long uint32_t;

/**
 * @typedef uint64_t
 * @brief Alias of the type "unsigned long long"
 */

typedef unsigned long long uint64_t;

/**
 * @typedef unsigned_t
 * @brief Alias of the type "unsigned"
 */

typedef unsigned unsigned_t;

/**
 *
 */

/**
 * @typedef real32_t
 * @brief Alias of the type "float"
 */

typedef float real32_t;

/**
 * @typedef float32_t
 * @brief Alias of the type "float"
 */

typedef float float32_t;

/**
 * @typedef real64_t
 * @brief Alias of the type "double"
 */

typedef double real64_t;

/**
 * @typedef float64_t
 * @brief Alias of the type "double"
 */

typedef double float64_t;

/**
 *
 */

/**
 * @typedef void_t
 * @brief Alias of the type void*.
 */

typedef void ( *void_t );

/**
 * @typedef addr_t
 * @brief Alias of the type "unsigned long*"
 */

typedef unsigned long* addr_t;

/**
 *
 */

/**
 * @typedef vint8_t
 * @brief Alias of the type "volatile signed char"
 */

typedef volatile signed char vint8_t;

/**
 * @typedef vint16_t
 * @brief Alias of the type "volatile signed short"
 */

typedef volatile signed short vint16_t;

/**
 * @typedef vint32_t
 * @brief Alias of the type "volatile signed long"
 */

typedef volatile signed long vint32_t;

/**
 * @typedef vuint8_t
 * @brief Alias of the type "volatile unsigned char"
 */

typedef volatile unsigned char vuint8_t;

/**
 * @typedef vuint16_t
 * @brief Alias of the type "volatile unsigned short"
 */

typedef volatile unsigned short vuint16_t;

/**
 * @typedef vuint32_t
 * @brief Alias of the type "volatile unsigned long"
 */

typedef volatile unsigned long vuint32_t;

/**
 *
 */

/**
 * @typedef T_str8
 * @brief Alias of the type "char*"
 */

typedef char* T_str8;

/**
 * @typedef T_str16
 * @brief Alias of the type "short*"
 */

typedef short* T_str16;

/**
 * @typedef T_str32
 * @brief Alias of the type "long*"
 */

typedef long* T_str32;

/**
 *
 */

#endif