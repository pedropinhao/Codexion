/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wait_for_dongles.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 21:20:57 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/28 21:23:36 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "routines/routines.h"
#include "types.h"
#include "utils/utils.h"
#include "heap/heap.h"

/**
 * @brief Enqueues one request on both dongles while locking the pair.
 * @param coder Coder requesting the dongles.
 * @param request Request record copied into both queues.
 * @return OK when both queues have room, otherwise ERROR_HEAP_QUEUE.
 */
static t_status	dongle_push(t_coder *coder, t_request *request)
{
	lock_dongles(coder);
	if (coder->right->queue.size >= 0 && coder->right->queue.size < 2
		&& coder->left->queue.size >= 0 && coder->left->queue.size < 2)
		return (queue_push(&coder->left->queue, *request),
			queue_push(&coder->right->queue, *request),
			unlock_dongles(coder),
			OK);
	unlock_dongles(coder);
	return (ERROR_HEAP_QUEUE);
}

/**
 * @brief Queues a coder's request and retries acquisition until it can proceed.
 * @param coder Coder waiting for both dongles.
 * @return OK on acquisition, SIM_STOPPED on shutdown, or a timing/queue error.
 */
t_status	wait_for_dongles(t_coder *coder)
{
	t_status	status;
	t_request	request;

	init_request(coder, &request);
	status = dongle_push(coder, &request);
	if (status != OK)
		return (status);
	while (!simulation_is_stopped(coder->sim))
	{
		status = take_dongles(coder, &request);
		if (status == OK)
			return (status);
		if (status == DONGLE_BUSY || status == DONGLE_COOLING
			|| status == RETRY_DONGLE_AQUISION)
		{
			status = sleep_function(coder->sim, 1);
			if (status == ERROR_CLOCK)
				return (simulation_stop_setter(coder->sim), status);
		}
		if (status == ERROR_CLOCK)
			return (simulation_stop_setter(coder->sim), status);
	}
	return (SIM_STOPPED);
}
