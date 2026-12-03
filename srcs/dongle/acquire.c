/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   acquire.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:00:00 by psilva-p          #+#    #+#             */
/*   Updated: 2026/12/01 19:00:00 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap/heap.h"
#include "dongle/dongle.h"
#include "simulation/simulation.h"
#include "time/time.h"

static t_status	grant_pair(t_coder *coder)
{
	t_request	removed;
	t_status	status;

	queue_pop(&coder->left->queue, &removed);
	queue_pop(&coder->right->queue, &removed);
	coder->left->held = true;
	coder->right->held = true;
	status = notify_dongle(coder->left);
	if (notify_dongle(coder->right) != OK)
		status = ERROR_COND_BROADCAST;
	return (status);
}

/**
 * @brief Acquires both dongles or waits for the blocking queue to change.
 * @param coder Coder attempting to acquire its two dongles.
 * @param request Request already present in both dongle queues.
 * @return OK, a retry after wake, or an explicit clock/condition error.
 */
t_status	take_dongles(t_coder *coder, t_request *request)
{
	long		now_ms;
	t_status	status;

	lock_dongles(coder);
	now_ms = get_time();
	if (now_ms < 0)
		return (unlock_dongles(coder),
			simulation_error_setter(coder->sim, ERROR_CLOCK), ERROR_CLOCK);
	if (request_is_ready(coder->left, request, now_ms)
		&& request_is_ready(coder->right, request, now_ms))
	{
		status = grant_pair(coder);
		unlock_dongles(coder);
		if (status != OK)
			simulation_error_setter(coder->sim, status);
		return (status);
	}
	status = wait_for_blocking_dongle(coder->left, coder->right,
			request, now_ms);
	if (status != OK)
		simulation_error_setter(coder->sim, status);
	else
		status = RETRY_DONGLE_AQUISION;
	return (status);
}
