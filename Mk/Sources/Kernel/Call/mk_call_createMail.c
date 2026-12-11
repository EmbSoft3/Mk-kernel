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
* @file mk_call_createMail.c
* @brief Definition of the mk_call_createMail function.
* @date August 24, 2020
*
*/

#include "mk_kernel_api.h"

/**
 * @internal
 * @brief
 * @endinternal
 */

static T_mkCode mk_call_initMail ( T_mkMail* p_mkMail, uint32_t p_mkAreaType, uint32_t p_mkItemNumber, uint32_t p_mkItemSize, T_mkAddr p_mkAddr )
{
   T_mkCode l_result = K_MK_OK;
   T_mkMailItem* l_previousItem = K_MK_NULL, *l_newItem = K_MK_NULL;
   uint32_t l_counter;
   
   /* Initialize the communication attributes of the message box */
   p_mkMail->unused.item = K_MK_NULL;

   /* Initialize the synchronization attributes of the message box */
   p_mkMail->poster.type = K_MK_ID_MAIL | ( p_mkAreaType & K_MK_AREA_PROTECTED );
   p_mkMail->pender.type = K_MK_ID_MAIL | ( p_mkAreaType & K_MK_AREA_PROTECTED );
   p_mkMail->poster.item = K_MK_NULL;
   p_mkMail->pender.item = K_MK_NULL;
   p_mkMail->poster.pendingList.current = K_MK_NULL;
   p_mkMail->pender.pendingList.current = K_MK_NULL;

   /* Initialize the number and the size of the messages of the box */
   p_mkMail->msgSize = p_mkItemSize;
   p_mkMail->msgNumber = p_mkItemNumber;

   /* Initialize the base address of the message area */
   p_mkMail->msgAddr = p_mkAddr;

   /* Initialize the address of the owner of the box */
   p_mkMail->createByAddr = g_mkScheduler.currentTask->owner;
   
   /* Check the number of messages available in the pool */
   if ( g_mkMailItemPool.pool.count >= p_mkItemNumber)
   {
      /* For the number of items to be allocated */
      for ( l_counter = 0 ; ( l_counter < p_mkItemNumber ) && ( l_result == K_MK_OK ) ; l_counter++ )
      {
         /* Allocate an item */
         l_newItem = mk_pool_alloc ( &g_mkMailItemPool.pool, K_MK_POOL_NO_CLEAR ); 
         
         /* If the allocation succeeded */
         if ( l_newItem != K_MK_NULL )
         {
            /* Configure the attributes of the item */
            l_newItem->task = K_MK_NULL;
            l_newItem->next = K_MK_NULL;
            l_newItem->pnt = ( uint32_t* ) p_mkAddr;
                     
            /* If the first item has just been created */
            if ( l_previousItem == K_MK_NULL )
            {
               /* The first item must be stored in the message box structure */
               p_mkMail->unused.item = l_newItem;
            }

            else
            {
               /* Configure the next element of the previous pointer */
               l_previousItem->next = l_newItem;
            }

            /* Write the address of the item */
            l_previousItem = l_newItem;

            /* Update the address of the next message */
            p_mkAddr = ( uint32_t* ) ( ( uint32_t* ) p_mkAddr + p_mkItemSize );
         }

         else
         {
            l_result = K_MK_ERROR_MALLOC;
         }
      }

      /* If an error occurred */
      if ( l_result != K_MK_OK )
      {
         /* Deallocate the chain of items */
         l_previousItem = p_mkMail->unused.item;
         
         while ( l_previousItem != K_MK_NULL )
         {
            l_newItem = l_previousItem->next;
            ( void ) mk_pool_free ( &g_mkMailItemPool.pool, ( T_mkAddr ) l_previousItem );
            l_previousItem = l_newItem;
         } 
      }

      else
      {
         /* Do nothing */
      }
   }

   else
   {
      l_result = K_MK_ERROR_MALLOC;
   }

   return ( l_result );
}

/**
 * @internal
 * @brief
 * @endinternal
 */

void mk_call_createMail ( T_mkSVCObject* p_mkObject )
{
   T_mkMail* l_mail = K_MK_NULL;

   /* Retrieve the address of the memory area associated with the box */
   T_mkPoolArea* l_area = p_mkObject->data [ K_MK_OFFSET_AREA ];
   uint64_t l_bytesNeeded = 0, l_bytesAvailable = 0;
   uint32_t l_privilegedArea;

   /* Retrieve the characteristics of the box */
   uint32_t l_type = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_AREA_TYPE ];
   uint32_t l_msgSize = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_CHUNK_SIZE ];
   uint32_t l_msgNumber = ( uint32_t ) p_mkObject->data [ K_MK_OFFSET_CHUNK_COUNT ];

   /* Retrieve the execution level of the current task */
   uint32_t l_right = _mk_scheduler_privileged ( );

   p_mkObject->result = K_MK_OK;

   /* If the parameters are valid */
   if ( ( l_area != K_MK_NULL ) && ( l_msgSize != 0 ) && ( l_msgNumber != 0 ) )
   {
      /* Retrieve the type of the area where the box will be created */
      l_privilegedArea  = _mk_memory_isPrivilegedArea ( ( uint8_t* ) l_area );
      l_privilegedArea |= _mk_memory_isPrivilegedArea ( ( uint8_t* ) l_area + sizeof ( T_mkPoolArea ) - 1 );

      /* If the argument provided by the user is in a non-privileged area */
      if ( l_privilegedArea != K_MK_AREA_PROTECTED )
      {
         l_privilegedArea |= _mk_memory_isPrivilegedArea ( ( uint8_t* ) l_area->currentAddr );
         l_privilegedArea |= _mk_memory_isPrivilegedArea ( ( uint8_t* ) l_area->lastAddr );
      }
      
      else
      {
         /* Do nothing */
      }      
      
      /* If the system call was performed by a non-privileged task and if the box is protected or its buffer is in privileged memory */
      if ( ( l_right == K_MK_MODE_THREAD ) && 
         ( ( l_privilegedArea != K_MK_AREA_UNPROTECTED ) || ( ( l_type & K_MK_AREA_PROTECTED ) == K_MK_AREA_PROTECTED ) ) )
      {
         /* Trigger the routine handling the rights errors */
         mk_handler_rightFault ( );

         p_mkObject->result = K_MK_ERROR_RIGHT;
      }

      else
      {
         /* If the memory area can be allocated */
         if ( l_area->currentAddr <= l_area->lastAddr )
         {
            /* Check the arguments provided by the user */
            l_bytesNeeded    = ( uint64_t ) 4 * ( uint64_t ) l_msgSize * ( uint64_t ) l_msgNumber;
            l_bytesAvailable = ( uint64_t ) ( ( ( uint8_t* ) l_area->lastAddr - ( uint8_t* ) l_area->currentAddr ) + 4 );

            /* If the memory area can be allocated */
            if ( l_bytesAvailable >= l_bytesNeeded )
            {
               /* Allocate a box in the privileged space */
               l_mail = mk_pool_alloc ( &g_mkMailPool.pool, K_MK_POOL_CLEAR );

               /* If no error occurred */
               if ( l_mail != K_MK_NULL )
               {
                  /* Initialize the message box */
                  p_mkObject->result = mk_call_initMail ( l_mail, l_type, l_msgNumber, l_msgSize, l_area->currentAddr );
                  
                  /* If an error occurred */
                  if ( p_mkObject->result != K_MK_OK )
                  {
                     /* Reset the message box */
                     _writeBytes ( ( void_t ) l_mail, 0xFF, sizeof ( T_mkMail ) );

                     /* Free the allocated memory */
                     ( void ) mk_pool_free ( &g_mkMailPool.pool, ( T_mkAddr ) l_mail );

                     /* Reset the result */
                     l_mail = K_MK_NULL;
                  }

                  else
                  {
                     /* Do nothing */
                  }               
               }

               else
               {
                  p_mkObject->result = K_MK_ERROR_MALLOC;
               }
            }

            else
            {
               p_mkObject->result = K_MK_ERROR_PARAM;
            }   
         }

         else
         {
            p_mkObject->result = K_MK_ERROR_PARAM;
         }
      }
   }

   else
   {
      p_mkObject->result = K_MK_ERROR_PARAM;
   }

   /* Write the result */
   p_mkObject->handle = ( T_mkAddr ) l_mail;

   return;
}