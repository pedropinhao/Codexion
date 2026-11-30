/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:21:29 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/25 16:24:57 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap/heap.h"

/**
 * @brief Initializes a heap with its ordering comparator.
 * @param queue Heap to initialize.
 * @param compare Function that determines request priority.
 * @return OK.
 */
t_status	init_queue(t_heap *queue,
		bool (*compare)(const t_request *first, const t_request *second))
{
	queue->size = 0;
	queue->compare = compare;
	return (OK);
}
