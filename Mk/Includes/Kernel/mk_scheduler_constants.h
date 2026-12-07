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
* @file mk_scheduler_constants.h
* @brief Declaration of the constants dedicated to the kernel scheduler.
* @date March 6, 2018
*
*/

#ifndef MK_SCHEDULER_CONSTANTS_H
#define MK_SCHEDULER_CONSTANTS_H

/**
 * @def K_MK_SCHEDULER_BASE_PRIORITY
 * @brief This constant defines the priority value of the SYSTICK and PENDSV exceptions.
 */

#define K_MK_SCHEDULER_BASE_PRIORITY 15

/**
 * @def K_MK_SCHEDULER_MASK_PRIORITY
 * @brief This constant defines the value of the priority mask applied to the BASEPRI
 *        register during system calls. It allows masking the interrupt vectors whose
 *        priority is greater than or equal to the BASEPRI register.\n
 *        This constant can be modified by the user. The value can range from 1 to 15.
 * @warning Modifying this constant is not recommended.
 */

#define K_MK_SCHEDULER_MASK_PRIORITY 8

/**
 * @def K_MK_SCHEDULER_IDLE_PRIORITY
 * @brief This constant defines the value of the priority mask applied to the BASEPRI
 *        register when idle. It allows unmasking all the interrupt vectors.
 */

#define K_MK_SCHEDULER_IDLE_PRIORITY 0

/**
 * @def K_MK_SCHEDULER_SVC_PRIORITY
 * @brief This constant defines the priority value applied to the SVC interrupt vector.\n
 *        This constant can be modified by the user. The value can range from 0 to 14.
 *        It must not be equal to the value K_MK_SCHEDULER_MASK_PRIORITY.
 * @warning Modifying this constant is not recommended.
 */

#define K_MK_SCHEDULER_SVC_PRIORITY ( K_MK_SCHEDULER_MASK_PRIORITY - 1 )

/**
 * @def K_MK_SCHEDULER_MAX_NUMBER_OF_TASKS
 * @brief This constant defines the total number of tasks that can be allocated.
 *        This constant can be modified by the user. It must be different from the
 *        value 0.
 */

#define K_MK_SCHEDULER_MAX_NUMBER_OF_TASKS 32

/**
 * @def K_MK_SCHEDULER_MAX_NUMBER_OF_POOLS
 * @brief This constant defines the total number of fixed-size allocation managers that can be allocated.
 *        This constant can be modified by the user. It must be different from the
 *        value 0.
 */

#define K_MK_SCHEDULER_MAX_NUMBER_OF_POOLS 48

/**
 * @def K_MK_SCHEDULER_MAX_NUMBER_OF_MAILS
 * @brief This constant defines the total number of mailboxes that can be allocated.
 *        This constant can be modified by the user. It must be different from the
 *        value 0.
 */

#define K_MK_SCHEDULER_MAX_NUMBER_OF_MAILS 48

/**
 * @def K_MK_SCHEDULER_MAX_NUMBER_OF_ITEMS
 * @brief This constant defines the total number of mailbox items that can be allocated.
 *        This constant can be modified by the user. It must be different from the
 *        value 0 and greater than \ref K_MK_SCHEDULER_MAX_NUMBER_OF_MAILS.
 */

#define K_MK_SCHEDULER_MAX_NUMBER_OF_ITEMS 768

/**
 * @def K_MK_SCHEDULER_MAX_NUMBER_OF_EVENTS
 * @brief This constant defines the total number of event fields that can be allocated.
 *        This constant can be modified by the user. It must be different from the
 *        value 0.
 */

#define K_MK_SCHEDULER_MAX_NUMBER_OF_EVENTS 100

/**
 * @def K_MK_SCHEDULER_MAX_NUMBER_OF_MUTEX
 * @brief This constant defines the total number of mutexes that can be allocated.
 *        This constant can be modified by the user. It must be different from the
 *        value 0.
 */

#define K_MK_SCHEDULER_MAX_NUMBER_OF_MUTEX 32

/**
 * @def K_MK_SCHEDULER_MAX_NUMBER_OF_SEMAPHORES
 * @brief This constant defines the total number of semaphores that can be allocated.
 *        This constant can be modified by the user. It must be different from the
 *        value 0.
 */

#define K_MK_SCHEDULER_MAX_NUMBER_OF_SEMAPHORES 32

/**
 * @def K_MK_SCHEDULER_MAX_NUMBER_OF_CALLBACK_HANDLERS
 * @brief This constant defines the total number of callback handlers that can be allocated.
 *        This constant can be modified by the user. It must be different from the
 *        value 0.
 */

#define K_MK_SCHEDULER_MAX_NUMBER_OF_CALLBACK_HANDLERS 32

/**
 * @def K_MK_SCHEDULER_MAX_NUMBER_OF_CALLBACK_FUNCTIONS
 * @brief This constant defines the total number of callback functions that can be allocated.
 *        This constant can be modified by the user. It must be different from the
 *        value 0.
 */

#define K_MK_SCHEDULER_MAX_NUMBER_OF_CALLBACK_FUNCTIONS 48

/**
 * @def K_MK_SCHEDULER_PRIORITY_NUMBER
 * @brief This constant defines the number of priorities supported by the scheduler.
 *        This number cannot change at runtime, only at compile time.\n
 *        This constant can be modified by the user. The value can range from 1 to 32.
 */

#define K_MK_SCHEDULER_PRIORITY_NUMBER 10

/**
 * @def K_MK_SCHEDULER_CPU_LOAD_RATE
 * @brief This constant defines the period of the CPU load computation, in multiples of the
 *        system tick.\n
 *        This constant can be modified by the user. It must be different from the
 *        value 0.
 */

#define K_MK_SCHEDULER_CPU_LOAD_RATE 1000

/**
 *
 */

/**
 * @def K_MK_SCHEDULER_OFFSET_STATUS_REGISTER
 * @brief This constant defines the position of the scheduler status register.
 */

#define K_MK_SCHEDULER_OFFSET_STATUS_REGISTER ( 16 + ( 4 * K_MK_SCHEDULER_PRIORITY_NUMBER ) )

/**
 * @def K_MK_SCHEDULER_OFFSET_PRIORITY_REGISTER
 * @brief This constant defines the position of the scheduler priority register.
 */

#define K_MK_SCHEDULER_OFFSET_PRIORITY_REGISTER ( 20 + ( 4 * K_MK_SCHEDULER_PRIORITY_NUMBER ) )

/**
 * @def K_MK_SCHEDULER_OFFSET_TICK_REGISTER
 * @brief This constant defines the position of the scheduler counting register (tick).
 */

#define K_MK_SCHEDULER_OFFSET_TICK_REGISTER ( 24 + ( 4 * K_MK_SCHEDULER_PRIORITY_NUMBER ) )

/**
 * @def K_MK_SCHEDULER_OFFSET_LOAD_REGISTER
 * @brief This constant defines the position of the scheduler counting register (load).
 */

#define K_MK_SCHEDULER_OFFSET_LOAD_REGISTER ( 32 + ( 4 * K_MK_SCHEDULER_PRIORITY_NUMBER ) )

/**
 * @def K_MK_SCHEDULER_OFFSET_IDLE_TASK
 * @brief This constant defines the position of the idle task.
 */

#define K_MK_SCHEDULER_OFFSET_IDLE_TASK ( 56 + ( 4 * K_MK_SCHEDULER_PRIORITY_NUMBER ) )

/**
 *
 */

#endif