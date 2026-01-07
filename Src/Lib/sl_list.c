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
 * Linked sl_list library implementation.
 *
 * \author Adam Dunkels <adam@sics.se>
 *
 */

/**
 * \addtogroup sl_list
 * @{
 */

#include "sl_list.h"

#define NULL 0

struct sl_list {
  struct sl_list *next;
};

/*---------------------------------------------------------------------------*/
/**
 * Initialize a sl_list.
 *
 * This function initalizes a sl_list. The sl_list will be empty after this
 * function has been called.
 *
 * \param sl_list The sl_list to be initialized.
 */
void
sl_list_init(sl_list_t sl_list)
{
  *sl_list = NULL;
}
/*---------------------------------------------------------------------------*/
/**
 * Get a pointer to the first element of a sl_list.
 *
 * This function returns a pointer to the first element of the
 * sl_list. The element will \b not be removed from the sl_list.
 *
 * \param sl_list The sl_list.
 * \return A pointer to the first element on the sl_list.
 *
 * \sa sl_list_tail()
 */
void *
sl_list_head(sl_list_t sl_list)
{
  return *sl_list;
}
/*---------------------------------------------------------------------------*/
/**
 * Duplicate a sl_list.
 *
 * This function duplicates a sl_list by copying the sl_list reference, but
 * not the elements.
 *
 * \note This function does \b not copy the elements of the sl_list, but
 * merely duplicates the pointer to the first element of the sl_list.
 *
 * \param dest The destination sl_list.
 * \param src The source sl_list.
 */
void
sl_list_copy(sl_list_t dest, sl_list_t src)
{
  *dest = *src;
}
/*---------------------------------------------------------------------------*/
/**
 * Get the tail of a sl_list.
 *
 * This function returns a pointer to the elements following the first
 * element of a sl_list. No elements are removed by this function.
 *
 * \param sl_list The sl_list
 * \return A pointer to the element after the first element on the sl_list.
 *
 * \sa sl_list_head()
 */
void *
sl_list_tail(sl_list_t sl_list)
{
  struct sl_list *l;
  
  if(*sl_list == NULL) {
    return NULL;
  }
  
  for(l = *sl_list; l->next != NULL; l = l->next);
  
  return l;
}
/*---------------------------------------------------------------------------*/
/**
 * Add an item at the end of a sl_list.
 *
 * This function adds an item to the end of the sl_list.
 *
 * \param sl_list The sl_list.
 * \param item A pointer to the item to be added.
 *
 * \sa sl_list_push()
 *
 */
void
sl_list_add(sl_list_t sl_list, void *item)
{
  struct sl_list *l;

  /* Make sure not to add the same element twice */
  sl_list_remove(sl_list, item);

  ((struct sl_list *)item)->next = NULL;
  
  l = sl_list_tail(sl_list);

  if(l == NULL) {
    *sl_list = item;
  } else {
    l->next = item;
  }
}
/*---------------------------------------------------------------------------*/
/**
 * Add an item to the start of the sl_list.
 */
void
sl_list_push(sl_list_t sl_list, void *item)
{
  /*  struct sl_list *l;*/

  /* Make sure not to add the same element twice */
  sl_list_remove(sl_list, item);

  ((struct sl_list *)item)->next = *sl_list;
  *sl_list = item;
}
/*---------------------------------------------------------------------------*/
/**
 * Remove the last object on the sl_list.
 *
 * This function removes the last object on the sl_list and returns it.
 *
 * \param sl_list The sl_list
 * \return The removed object
 *
 */
void *
sl_list_chop(sl_list_t sl_list)
{
  struct sl_list *l, *r;
  
  if(*sl_list == NULL) {
    return NULL;
  }
  if(((struct sl_list *)*sl_list)->next == NULL) {
    l = *sl_list;
    *sl_list = NULL;
    return l;
  }
  
  for(l = *sl_list; l->next->next != NULL; l = l->next);

  r = l->next;
  l->next = NULL;
  
  return r;
}
/*---------------------------------------------------------------------------*/
/**
 * Remove the first object on a sl_list.
 *
 * This function removes the first object on the sl_list and returns a
 * pointer to it.
 *
 * \param sl_list The sl_list.
 * \return Pointer to the removed element of sl_list.
 */
/*---------------------------------------------------------------------------*/
void *
sl_list_pop(sl_list_t sl_list)
{
  struct sl_list *l;
  l = *sl_list;
  if(*sl_list != NULL) {
    *sl_list = ((struct sl_list *)*sl_list)->next;
  }

  return l;
}
/*---------------------------------------------------------------------------*/
/**
 * Remove a specific element from a sl_list.
 *
 * This function removes a specified element from the sl_list.
 *
 * \param sl_list The sl_list.
 * \param item The item that is to be removed from the sl_list.
 *
 */
/*---------------------------------------------------------------------------*/
void
sl_list_remove(sl_list_t sl_list, void *item)
{
  struct sl_list *l, *r;
  
  if(*sl_list == NULL) {
    return;
  }
  
  r = NULL;
  for(l = *sl_list; l != NULL; l = l->next) {
    if(l == item) {
      if(r == NULL) {
	/* First on sl_list */
	*sl_list = l->next;
      } else {
	/* Not first on sl_list */
	r->next = l->next;
      }
      l->next = NULL;
      return;
    }
    r = l;
  }
}
/*---------------------------------------------------------------------------*/
/**
 * Get the length of a sl_list.
 *
 * This function counts the number of elements on a specified sl_list.
 *
 * \param sl_list The sl_list.
 * \return The length of the sl_list.
 */
/*---------------------------------------------------------------------------*/
int
sl_list_length(sl_list_t sl_list)
{
  struct sl_list *l;
  int n = 0;

  for(l = *sl_list; l != NULL; l = l->next) {
    ++n;
  }

  return n;
}
/*---------------------------------------------------------------------------*/
/**
 * \brief      Insert an item after a specified item on the sl_list
 * \param sl_list The sl_list
 * \param previtem The item after which the new item should be inserted
 * \param newitem  The new item that is to be inserted
 * \author     Adam Dunkels
 *
 *             This function inserts an item right after a specified
 *             item on the sl_list. This function is useful when using
 *             the sl_list module to ordered sl_lists.
 *
 *             If previtem is NULL, the new item is placed at the
 *             start of the sl_list.
 *
 */
void
sl_list_insert(sl_list_t sl_list, void *previtem, void *newitem)
{
  if(previtem == NULL) {
    sl_list_push(sl_list, newitem);
  } else {
  
    ((struct sl_list *)newitem)->next = ((struct sl_list *)previtem)->next;
    ((struct sl_list *)previtem)->next = newitem;
  }
}
/*---------------------------------------------------------------------------*/
/**
 * \brief      Get the next item following this item
 * \param item A sl_list item
 * \returns    A next item on the sl_list
 *
 *             This function takes a sl_list item and returns the next
 *             item on the sl_list, or NULL if there are no more items on
 *             the sl_list. This function is used when iterating through
 *             sl_lists.
 */
void *
sl_list_item_next(void *item)
{
  return item == NULL? NULL: ((struct sl_list *)item)->next;
}
/*---------------------------------------------------------------------------*/
/** @} */
