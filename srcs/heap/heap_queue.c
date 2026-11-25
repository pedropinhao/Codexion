/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_queue.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:37:41 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/25 16:25:01 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap/heap.h"
#include "types.h"
#include <pthread.h>
#include <stdbool.h>

static void	swap(t_request *first, t_request *second)
{
	t_request	tmp;

	tmp = *first;
	*first = *second;
	*second = tmp;
}

static void	shift_up(t_heap *queue, int idx)
{
	int	parent;

	while (idx > 0)
	{
		parent = ((idx - 1) / 2);
		if (!queue->compare(&queue->requests[idx], &queue->requests[parent]))
			break ;
		swap(&queue->requests[idx], &queue->requests[parent]);
		idx = parent;
	}
}

static void	shift_down(t_heap *queue, int idx)
{
	int	child;

	while (((2 * idx) + 1) < queue->size)
	{
		child = ((2 * idx) + 1);
		if (queue->compare(&queue->requests[child], &queue->requests[idx]))
			swap(&queue->requests[idx], &queue->requests[child]);
		idx = child;
	}
}

t_status	queue_push(t_heap *queue, t_request new_request)
{
	if (queue->size >= 2)
		return (ERROR_HEAP_QUEUE);
	queue->requests[queue->size] = new_request;
	queue->size++;
	shift_up(queue, queue->size - 1);
	return (OK);
}

t_status	queue_pop(t_heap *queue, t_request *out)
{
	if (queue->size == 0)
		return (ERROR_HEAP_QUEUE);
	*out = queue->requests[0];
	queue->size--;
	queue->requests[0] = queue->requests[queue->size];
	shift_down(queue, 0);
	return (OK);
}
