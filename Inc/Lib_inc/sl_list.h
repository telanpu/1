/*
 * Copyright (c) 2004, Swedish Institute of Computer Science.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this sl_list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this sl_list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the Institute nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE INSTITUTE AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE INSTITUTE OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 * This file is part of the Contiki operating system.
 *
 * Author: Adam Dunkels <adam@sics.se>
 *
 */

/**
 * \file
 * Linked sl_list manipulation routines.
 * \author Adam Dunkels <adam@sics.se>
 *
 */

/** \addtogroup lib
    @{ */
/**
 * \defgroup sl_list Linked sl_list library
 *
 * The linked sl_list library provides a set of functions for
 * manipulating linked sl_lists.
 *
 * A linked sl_list is made up of elements where the first element \b
 * must be a pointer. This pointer is used by the linked sl_list library
 * to form sl_lists of the elements.
 *
 * Lists are declared with the SL_LIST() macro. The declaration specifies
 * the name of the sl_list that later is used with all sl_list functions.
 *
 * Lists can be manipulated by inserting or removing elements from
 * either sides of the sl_list (sl_list_push(), sl_list_add(), sl_list_pop(),
 * sl_list_chop()). A specified element can also be removed from inside a
 * sl_list with sl_list_remove(). The head and tail of a sl_list can be
 * extracted using sl_list_head() and sl_list_tail(), respectively.
 *
 * @{
 */

#ifndef SL_LIST_H_
#define SL_LIST_H_

#define SL_LIST_CONCAT2(s1, s2) s1##s2
#define SL_LIST_CONCAT(s1, s2) SL_LIST_CONCAT2(s1, s2)

/**
 * Declare a linked sl_list.
 *
 * This macro declares a linked sl_list with the specified \c type. The
 * type \b must be a structure (\c struct) with its first element
 * being a pointer. This pointer is used by the linked sl_list library to
 * form the linked sl_lists.
 *
 * The sl_list variable is declared as static to make it easy to use in a
 * single C module without unnecessarily exporting the name to other
 * modules. 
 *
 * \param name The name of the sl_list.
 */
#define SL_LIST(name) \
         static void *SL_LIST_CONCAT(name,_sl_list) = NULL; \
         static sl_list_t name = (sl_list_t)&SL_LIST_CONCAT(name,_sl_list)

/**
 * Declare a linked sl_list inside a structure declaraction.
 *
 * This macro declares a linked sl_list with the specified \c type. The
 * type \b must be a structure (\c struct) with its first element
 * being a pointer. This pointer is used by the linked sl_list library to
 * form the linked sl_lists.
 *
 * Internally, the sl_list is defined as two items: the sl_list itself and a
 * pointer to the sl_list. The pointer has the name of the parameter to
 * the macro and the name of the sl_list is a concatenation of the name
 * and the suffix "_sl_list". The pointer must point to the sl_list for the
 * sl_list to work. Thus the sl_list must be initialized before using.
 *
 * The sl_list is initialized with the SL_LIST_STRUCT_INIT() macro.
 *
 * \param name The name of the sl_list.
 */
#define SL_LIST_STRUCT(name) \
         void *SL_LIST_CONCAT(name,_sl_list); \
         sl_list_t name

/**
 * Initialize a linked sl_list that is part of a structure.
 *
 * This macro sets up the internal pointers in a sl_list that has been
 * defined as part of a struct. This macro must be called before using
 * the sl_list.
 *
 * \param struct_ptr A pointer to the struct
 * \param name The name of the sl_list.
 */
#define SL_LIST_STRUCT_INIT(struct_ptr, name)                              \
    do {                                                                \
       (struct_ptr)->name = &((struct_ptr)->SL_LIST_CONCAT(name,_sl_list));   \
       (struct_ptr)->SL_LIST_CONCAT(name,_sl_list) = NULL;                    \
       sl_list_init((struct_ptr)->name);                                   \
    } while(0)

/**
 * The linked sl_list type.
 *
 */
typedef void ** sl_list_t;

void   sl_list_init(sl_list_t sl_list);
void * sl_list_head(sl_list_t sl_list);
void * sl_list_tail(sl_list_t sl_list);
void * sl_list_pop (sl_list_t sl_list);
void   sl_list_push(sl_list_t sl_list, void *item);

void * sl_list_chop(sl_list_t sl_list);

void   sl_list_add(sl_list_t sl_list, void *item);
void   sl_list_remove(sl_list_t sl_list, void *item);

int    sl_list_length(sl_list_t sl_list);

void   sl_list_copy(sl_list_t dest, sl_list_t src);

void   sl_list_insert(sl_list_t sl_list, void *previtem, void *newitem);

void * sl_list_item_next(void *item);

#endif /* SL_LIST_H_ */

/** @} */
/** @} */
