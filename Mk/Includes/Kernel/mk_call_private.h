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
* @file mk_call_private.h
* @brief Declaration of the private functions dedicated to the system calls.
* @date June 30, 2018
*
*/

#ifndef MK_CALL_PRIVATE_H
#define MK_CALL_PRIVATE_H

/**
 * @fn void mk_call_createTask ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );
 * @brief This function creates a new task and then, if necessary, performs a context switch.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return Not applicable.
 *
 */

void mk_call_createTask ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @fn void mk_call_createPool ( T_mkSVCObject* p_mkObject );
 * @brief This function allocates a new dynamic allocation manager in the privileged memory space of the kernel.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @return Not applicable.
 *
 */

void mk_call_createPool ( T_mkSVCObject* p_mkObject );

/**
 * @fn void mk_call_createMail ( T_mkSVCObject* p_mkObject );
 * @brief This function allocates a new message box in the privileged memory space of the kernel.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @return Not applicable.
 *
 */

void mk_call_createMail ( T_mkSVCObject* p_mkObject );

/**
 * @fn void mk_call_createEvent ( T_mkSVCObject* p_mkObject );
 * @brief This function allocates a new event field in the privileged memory space of the kernel.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @return Not applicable.
 *
 */

void mk_call_createEvent ( T_mkSVCObject* p_mkObject );

/**
 * @fn void mk_call_createMutex ( T_mkSVCObject* p_mkObject );
 * @brief This function allocates a new mutex in the privileged memory space of the kernel.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @return Not applicable.
 *
 */

void mk_call_createMutex ( T_mkSVCObject* p_mkObject );

/**
 * @fn void mk_call_createSemaphore ( T_mkSVCObject* p_mkObject );
 * @brief This function allocates a new semaphore in the privileged memory space of the kernel.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @return Not applicable.
 *
 */

void mk_call_createSemaphore ( T_mkSVCObject* p_mkObject );

/**
 * @fn void mk_call_createCallbackHandler ( T_mkSVCObject* p_mkObject );
 * @brief This function allocates a new callback function handler in the privileged memory space
 *        of the kernel.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @return Not applicable.
 *
 */

void mk_call_createCallbackHandler ( T_mkSVCObject* p_mkObject );

/**
 * @fn void mk_call_createCallbackFunction ( T_mkSVCObject* p_mkObject );
 * @brief This function allocates a new callback function in the privileged memory
 *        space of the kernel.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @return Not applicable.
 *
 */

void mk_call_createCallbackFunction ( T_mkSVCObject* p_mkObject );

/**
 * @fn void mk_call_delete ( T_mkSVCObject* p_mkObject );
 * @brief This function deallocates a dynamically allocated object.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 * @return Not applicable.
 *
 */

void mk_call_delete ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @fn void mk_call_create ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );
 * @brief This function executes an object creation system call.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 * @return Not applicable.
 *
 */

void mk_call_create ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @fn void mk_call_create ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );
 * @brief This function executes a task manipulation system call.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 * @return Not applicable.
 *
 */

void mk_call_handleTask ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @fn void mk_call_terminate ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );
 * @brief This function destroys a task and then performs a context switch.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return Not applicable.
 *
 */

void mk_call_terminate ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @fn void mk_call_yield ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );
 * @brief This function sets the running task to the ready state and then performs
 *        a context switch.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return Not applicable.
 *
 */

void mk_call_yield ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @fn void mk_call_sleep ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );
 * @brief This function sets the running task to the delayed state and then performs
 *        a context switch.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return Not applicable.
 *
 */

void mk_call_sleep ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @fn void mk_call_delay ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );
 * @brief This function sets the running task to the delayed state and then performs
 *        a context switch. The delay is a function of a reference time.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return Not applicable.
 *
 */

void mk_call_delay ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @fn void mk_call_suspend ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );
 * @brief This function sets the running task to the suspended state and then performs
 *        a context switch.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return Not applicable.
 *
 */

void mk_call_suspend ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @fn void mk_call_resume ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );
 * @brief This function sets a task to the ready state and then, if necessary, performs
 *        a context switch.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return Not applicable.
 *
 */

void mk_call_resume ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @fn void mk_call_priority ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );
 * @brief This function modifies the priority of a task and then, if necessary, performs a context switch.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return Not applicable.
 *
 */

void mk_call_priority ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @fn void mk_call_synchronise ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );
 * @brief This function synchronizes an object with a task and then, if necessary, performs a context switch.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return Not applicable.
 *
 */

void mk_call_synchronise ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @fn void mk_call_block ( T_mkSVCObject* p_mkObject, uint32_t p_mkType, uint32_t p_mkStatus );
 * @brief This function sets a task to the blocked state and performs a context switch.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkType   This parameter contains the type of the synchronization object.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return Not applicable.
 *
 */

void mk_call_block ( T_mkSVCObject* p_mkObject, uint32_t p_mkType, uint32_t p_mkStatus );

/**
 * @fn void mk_call_unblock ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );
 * @brief This function sets a blocked task to the ready state and then, if necessary, performs
 *        a context switch.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return Not applicable.
 *
 */

void mk_call_unblock ( T_mkSVCObject* p_mkObject, uint32_t p_mkStatus );

/**
 * @fn void mk_call_wakeTask ( T_mkList* p_mkList, T_mkTask* p_mkTask, uint32_t p_mkStatus );
 * @brief This function unblocks a task and adds it to the list of tasks ready to be executed.
 *
 * @param[in, out] p_mkList   This parameter contains the address of the blocked task list of a synchronization object.
 * @param[in, out] p_mkTask   This parameter contains the address of the task to unblock.
 * @param[in]      p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                            from an interrupt vector (1) or not (0).
 *
 * @return Not applicable.
 *
 */

void mk_call_wakeTask ( T_mkList* p_mkList, T_mkTask* p_mkTask, uint32_t p_mkStatus );

/**
 * @fn void mk_call_getTaskHandle ( T_mkSVCObject* p_mkObject );
 * @brief This function returns the instance of a task according to its identifier.
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 *
 * @return Not applicable.
 *
 */

void mk_call_getTaskHandle ( T_mkSVCObject* p_mkObject );

/**
 * @fn void mk_call_getTaskAttribute ( T_mkSVCObject* p_mkObject );
 * @brief This function returns an attribute of a task.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @return Not applicable.
 *
 */

void mk_call_getTaskAttribute ( T_mkSVCObject* p_mkObject );

/**
 * @fn void mk_call_getTaskLoad ( T_mkSVCObject* p_mkObject );
 * @brief This function returns the CPU load rate of a task.
 *
 * @param[in] p_mkObject This parameter contains the attributes of the system call.
 * @return Not applicable.
 *
 */

void mk_call_getTaskLoad ( T_mkSVCObject* p_mkObject );

/**
 * @fn void mk_call_swapList ( T_mkTask* p_mkOwner, uint32_t p_mkNewPriority );
 * @brief This function sets a task in a list of type READY or BLOCKED.
 *
 * @param[in,out] p_mkOwner       This parameter contains the address of the task owning a synchronization object
 *                                of type \ref T_mkMutex.
 * @param[in]     p_mkNewPriority This parameter contains the new priority to assign to the owner task.
 *
 * @return Not applicable.
 *
 */

void mk_call_swapList ( T_mkTask* p_mkOwner, uint32_t p_mkNewPriority );

/**
 * @fn mk_call_swapToReadyList ( T_mkTask* p_mkTask, uint32_t p_mkOldPriority, uint32_t p_mkNewPriority );
 * @brief This function sets a task in a list of type READY.
 *
 * @param[in] p_mkTask        This parameter contains the address of the task that must be set in a new list.
 * @param[in] p_mkOldPriority This parameter contains the current priority of the task.
 * @param[in] p_mkNewPriority This parameter contains the new priority to assign to the task.
 *
 * @return Not applicable.
 *
 */

void mk_call_swapToReadyList ( T_mkTask* p_mkTask, uint32_t p_mkOldPriority, uint32_t p_mkNewPriority );

/**
 * @fn void mk_call_swapToBlockedList ( T_mkList* p_mkList, T_mkTask* p_mkTask );
 * @brief This function sets a task in a list of type blocked.
 *
 * @param[in] p_mkList This parameter contains the address of the blocked list.
 * @param[in] p_mkTask This parameter contains the address of the blocked task.
 *
 * @return Not applicable.
 *
 */

void mk_call_swapToBlockedList ( T_mkList* p_mkList, T_mkTask* p_mkTask );

/**
 * @fn void mk_call_increasePriority ( uint32_t p_mkPriority );
 * @brief This function updates the value of the scheduler priority register. It sets the bit corresponding
 *        to the priority "p_mkPriority" to logic level "1".
 *
 * @param[in] p_mkPriority This parameter contains a priority value.
 * @return Not applicable.
 *
 */

void mk_call_increasePriority ( uint32_t p_mkPriority );

/**
 * @fn void mk_call_decreasePriority ( T_mkList* p_mkList, uint32_t p_mkPriority );
 * @brief This function updates the value of the scheduler priority register. It sets the bit corresponding
 *        to the priority "p_mkPriority" to logic level "0" only if the list "p_mkList" is empty.
 *
 * @param[in] p_mkList     This parameter contains the address of the list containing the tasks of priority "p_mkPriority".
 * @param[in] p_mkPriority This parameter contains a priority value.
 *
 * @return Not applicable.
 *
 */

void mk_call_decreasePriority ( T_mkList* p_mkList, uint32_t p_mkPriority );

/**
 * @fn void mk_call_inherit ( T_mkTask* p_mkTask );
 * @brief This function performs a priority inheritance between a task holding a synchronization object of type
 *        \ref T_mkMutex and a task waiting for this synchronization object.
 *
 * @param[in,out] p_mkTask This parameter contains the address of the task waiting for the synchronization object.
 * @return Not applicable.
 *
 */

void mk_call_inherit ( T_mkTask* p_mkTask );

/**
 * @fn void mk_call_disinherit ( T_mkList* p_mkList, T_mkTask* p_mkTask );
 * @brief This function performs a priority disinheritance between a task holding a synchronization object of type
 *        mutex and a task waiting for this synchronization object.\n
 *        The priority disinheritance is triggered on expiry of the timeout of the task waiting for the synchronization
 *        object.
 * @note  The priority disinheritance on release of the synchronization object is performed by the mk_call_disinheritTask function.
 *
 * @param[in] p_mkList This parameter contains the address of the list associated with the synchronization object.
 * @param[in] p_mkTask This parameter contains the address of the task waiting for the synchronization object.
 *
 * @return Not applicable.
 *
 */

void mk_call_disinherit ( T_mkList* p_mkList, T_mkTask* p_mkTask );

/**
 * @fn uint32_t mk_call_type ( T_mkAddr p_mkObject );
 * @brief This function returns the type of a synchronization object.
 * @param[in] p_mkObject This parameter contains the address of a synchronization object.
 *
 * @return This function returns one of the types contained in the structure \ref T_mkTaskSync.
 *
 */

uint32_t mk_call_type ( T_mkAddr p_mkObject );

/**
 * @fn T_mkCode mk_call_isProtectedObject ( uint32_t p_mkType, uint32_t p_mkStatus );
 * @brief This function checks that the task that made the system call has a sufficient rights level
 *        to manipulate a protected object.
 *
 * @param[in] p_mkType   This parameter contains the type of the memory space. A non-privileged task cannot
 *                       perform an action on a protected memory space (\ref K_MK_AREA_PROTECTED).
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return This function returns one of the following values:
 *         \li The value \ref K_MK_AREA_UNPROTECTED if the task that made the system call has a sufficient rights level.
 *         \li The value \ref K_MK_AREA_PROTECTED if the task that made the system call does not have a sufficient rights level.
 *
 * @warning Do not use. Reserved for the kernel.
 *
 */

uint32_t mk_call_isProtectedObject ( uint32_t p_mkType, uint32_t p_mkStatus );

/**
 * @fn uint32_t mk_call_isProtectedTask ( T_mkTask* p_mkTask, uint32_t p_mkStatus );
 * @brief This function checks that the task that made the system call has a sufficient rights level 
 *        to manipulate a privileged task.
 *
 * @param[in] p_mkTask   This parameter contains the address of the task to analyze. A non-privileged task cannot
 *                       perform an action on a privileged task.
 * @param[in] p_mkStatus This parameter contains a flag used to determine whether the system call was made
 *                       from an interrupt vector (1) or not (0).
 *
 * @return This function returns one of the following values:
 *         \li The value \ref K_MK_AREA_UNPROTECTED if the task that made the system call has a sufficient rights level.
 *         \li The value \ref K_MK_AREA_PROTECTED if the task that made the system call does not have a sufficient rights level.
 *
 * @warning Do not use. Reserved for the kernel.
 *
 */

uint32_t mk_call_isProtectedTask ( T_mkTask* p_mkTask, uint32_t p_mkStatus );

/**
 * @fn T_mkCode mk_call_isValidHandle ( T_mkAddr p_mkAreaAddr, uint32_t p_mkHandleNumber, uint32_t p_mkHandleSize, T_mkAddr p_mkHandle );
 * @brief This function determines whether the instance passed as a parameter is a valid instance by analyzing its memory address, alignment and
 *        its type.
 *
 * @param [in] p_mkAreaAddr     This parameter contains the base address where the instances are stored.
 * @param [in] p_mkHandleNumber This parameter contains the maximum number of instances that can be allocated.
 * @param [in] p_mkHandleSize   This parameter contains the size of the instance.
 * @param [in] p_mkHandle       This parameter contains the address of the instance to analyze.
 *
 * @return This function returns one of the following values:
 *         \li The value \ref K_MK_ERROR_PARAM if the instance is not valid.
 *         \li The value \ref K_MK_OK if the instance is valid.
 *
 * @warning Do not use. Reserved for the kernel.
 *
 */

T_mkCode mk_call_isValidHandle ( T_mkAddr p_mkAreaAddr, uint32_t p_mkHandleNumber, uint32_t p_mkHandleSize, T_mkAddr p_mkHandle );

/**
 *
 */

/**
 * @fn T_mkCallbackFunction _mk_call_addrToCallback ( T_mkAddr p_addr );
 * @brief This function converts a pointer of type \ref T_mkAddr into a function pointer of type \ref T_mkCallbackFunction.
 * @param [in] p_addr This parameter contains the address of a function of type \ref T_mkAddr.
 * @return This function returns the address of the function.
 *
 */

T_mkCallbackFunction _mk_call_addrToCallback ( T_mkAddr p_addr );

/**
 * @fn T_mkAddress _mk_call_addrToFunc ( T_mkAddr p_addr );
 * @brief This function converts a pointer of type \ref T_mkAddr into a function pointer of type \ref T_mkAddress.
 * @param [in] p_addr This parameter contains the address of a function of type \ref T_mkAddr.
 * @return This function returns the address of the function.
 *
 */

T_mkAddress _mk_call_addrToFunc ( T_mkAddr p_addr );

/**
 * @fn T_mkCallbackFunction _mk_call_addrToSync ( T_mkAddr p_addr );
 * @brief This function converts a pointer of type \ref T_mkAddr into a function pointer of type \ref T_mkSyncFunction.
 * @param [in] p_addr This parameter contains the address of a function of type \ref T_mkAddr.
 * @return This function returns the address of the function.
 *
 */

T_mkSyncFunction _mk_call_addrToSync ( T_mkAddr p_addr );

/**
 *
 */

/**
 * @fn T_mkAddr _mk_call_callbackToAddr ( T_mkCallbackFunction p_mkFunction );
 * @brief This function converts a function pointer of type \ref T_mkCallbackFunction into type \ref T_mkAddr.
 * @param [in] p_mkFunction This parameter contains the address of a function of type \ref T_mkCallbackFunction.
 * @return This function returns the address of the function.
 *
 */

T_mkAddr _mk_call_callbackToAddr ( T_mkCallbackFunction p_mkFunction );

/**
 * @fn T_mkAddr _mk_call_funcToAddr ( T_mkAddress p_mkFunction );
 * @brief This function converts a function pointer of type \ref T_mkAddress into type \ref T_mkAddr.
 * @param [in] p_mkFunction This parameter contains the address of a function of type \ref T_mkAddress.
 * @return This function returns the address of the function.
 *
 */

T_mkAddr _mk_call_funcToAddr ( T_mkAddress p_mkFunction );

/**
 * @fn T_mkAddr _mk_call_syncToAddr ( T_mkCallbackFunction p_mkFunction );
 * @brief This function converts a function pointer of type \ref T_mkSyncFunction into type \ref T_mkAddr.
 * @param [in] p_mkFunction This parameter contains the address of a function of type \ref T_mkSyncFunction.
 * @return This function returns the address of the function.
 *
 */

T_mkAddr _mk_call_syncToAddr ( T_mkSyncFunction p_mkFunction );

/**
 * @fn T_mkAddr _mk_call_eventToAddr ( T_mkEventSyncFunction p_mkFunction );
 * @brief This function converts a function pointer of type \ref T_mkEventSyncFunction into type \ref T_mkAddr.
 * @param [in] p_mkFunction This parameter contains the address of a function of type \ref T_mkEventSyncFunction.
 * @return This function returns the address of the function.
 *
 */

T_mkAddr _mk_call_eventToAddr ( T_mkEventSyncFunction p_mkFunction );

/**
 * @fn T_mkAddr _mk_call_mailToAddr ( T_mkEventSyncFunction p_mkFunction );
 * @brief This function converts a function pointer of type \ref T_mkMailSyncFunction into type \ref T_mkAddr.
 * @param [in] p_mkFunction This parameter contains the address of a function of type \ref T_mkMailSyncFunction.
 * @return This function returns the address of the function.
 *
 */

T_mkAddr _mk_call_mailToAddr ( T_mkMailSyncFunction p_mkFunction );

/**
 * @fn T_mkAddr _mk_call_mutexToAddr ( T_mkMutexSyncFunction p_mkFunction );
 * @brief This function converts a function pointer of type \ref T_mkMutexSyncFunction into type \ref T_mkAddr.
 * @param [in] p_mkFunction This parameter contains the address of a function of type \ref T_mkMutexSyncFunction.
 * @return This function returns the address of the function.
 *
 */

T_mkAddr _mk_call_mutexToAddr ( T_mkMutexSyncFunction p_mkFunction );

/**
 * @fn T_mkAddr _mk_call_semaphoreToAddr ( T_mkSemaphoreSyncFunction p_mkFunction );
 * @brief This function converts a function pointer of type \ref T_mkSemaphoreSyncFunction into type \ref T_mkAddr.
 * @param [in] p_mkFunction This parameter contains the address of a function of type \ref T_mkSemaphoreSyncFunction.
 * @return This function returns the address of the function.
 *
 */

T_mkAddr _mk_call_semaphoreToAddr ( T_mkSemaphoreSyncFunction p_mkFunction );

/**
 * @fn T_mkAddr _mk_call_poolTakeToAddr ( T_mkPoolTakeSyncFunction p_mkFunction );
 * @brief This function converts a function pointer of type \ref T_mkPoolTakeSyncFunction into type \ref T_mkAddr.
 * @param [in] p_mkFunction This parameter contains the address of a function of type \ref T_mkPoolTakeSyncFunction.
 * @return This function returns the address of the function.
 *
 */

T_mkAddr _mk_call_poolTakeToAddr ( T_mkPoolTakeSyncFunction p_mkFunction );

/**
 * @fn T_mkAddr _mk_call_poolReleaseToAddr ( T_mkPoolReleaseSyncFunction p_mkFunction );
 * @brief This function converts a function pointer of type \ref T_mkPoolReleaseSyncFunction into type \ref T_mkAddr.
 * @param [in] p_mkFunction This parameter contains the address of a function of type \ref T_mkPoolReleaseSyncFunction.
 * @return This function returns the address of the function.
 *
 */

T_mkAddr _mk_call_poolReleaseToAddr ( T_mkPoolReleaseSyncFunction p_mkFunction );

/**
 *
 */

#endif