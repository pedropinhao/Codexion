/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 18:52:00 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/29 00:00:15 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap/heap.h"
#include "routines/routines.h"
#include "types.h"
#include "utils/utils.h"
#include <pthread.h>
#include <stdbool.h>

/**
 * @brief Locks a coder's dongles in a consistent address order.
 * @param coder Coder whose adjacent dongles are locked.
 */
void	lock_dongles(t_coder *coder)
{
	if (coder->left == coder->right)
		pthread_mutex_lock(&coder->left->mutex);
	else if (coder->left < coder->right)
	{
		pthread_mutex_lock(&coder->left->mutex);
		pthread_mutex_lock(&coder->right->mutex);
	}
	else
	{
		pthread_mutex_lock(&coder->right->mutex);
		pthread_mutex_lock(&coder->left->mutex);
	}
}

/**
 * @brief Unlocks a coder's dongles in the same order used for locking.
 * @param coder Coder whose adjacent dongles are unlocked.
 */
void	unlock_dongles(t_coder *coder)
{
	if (coder->left == coder->right)
		pthread_mutex_unlock(&coder->left->mutex);
	else if (coder->left < coder->right)
	{
		pthread_mutex_unlock(&coder->left->mutex);
		pthread_mutex_unlock(&coder->right->mutex);
	}
	else
	{
		pthread_mutex_unlock(&coder->right->mutex);
		pthread_mutex_unlock(&coder->left->mutex);
	}
}

/**
 * @brief Releases both dongles and sets their next availability time.
 * @param coder Coder releasing the dongles.
 * @param cooldown Cooldown duration in milliseconds.
 * @return OK after the dongles have been released.
 */
t_status	release_dongles(t_coder *coder, long cooldown)
{
	long		now_ms;
	t_dongle	*left;
	t_dongle	*right;

	left = coder->left;
	right = coder->right;
	lock_dongles(coder);
	now_ms = get_time();
	left->held = false;
	left->ready_at_ms = now_ms + cooldown;
	right->held = false;
	right->ready_at_ms = now_ms + cooldown;
	unlock_dongles(coder);
	return (OK);
}

/**
 * @brief Creates a request using the coder deadline and next FIFO ticket.
 * @param coder Coder creating the request.
 * @param request Receives the request fields.
 */
void	init_request(t_coder *coder, t_request *request)
{
	long	deadline;

	pthread_mutex_lock(&coder->sim->state_mutex);
	deadline = coder->sim->config.time_to_burnout + coder->last_compile_ms;
	request->arrival_ticket = coder->sim->ticket;
	coder->sim->ticket++;
	request->id = coder->id;
	pthread_mutex_unlock(&coder->sim->state_mutex);
	request->deadline = deadline;
}

/**
 * @brief Takes both dongles if they are ready and this request tops both heaps.
 * @param coder Coder attempting to acquire the dongles.
 * @param req Request previously enqueued by the coder.
 * @return OK, or a busy, cooling, retry, or clock-error status.
 */
t_status	take_dongles(t_coder *coder, t_request	*req)
{
	long		now_ms;
	t_request	out;

	if (coder->left == coder->right)
		return (DONGLE_BUSY);
	lock_dongles(coder);
	now_ms = get_time();
	if (now_ms < 0)
		return (unlock_dongles(coder), ERROR_CLOCK);
	if (now_ms < coder->left->ready_at_ms || now_ms < coder->right->ready_at_ms)
		return (unlock_dongles(coder), DONGLE_COOLING);
	if (coder->left->held || coder->right->held)
		return (unlock_dongles(coder), DONGLE_BUSY);
	if (coder->left->queue.size != 0 && coder->right->queue.size != 0
		&& req->id == coder->left->queue.requests[0].id
		&& req->id == coder->right->queue.requests[0].id
		&& req->arrival_ticket == coder->right->queue.requests[0].arrival_ticket
		&& req->arrival_ticket == coder->left->queue.requests[0].arrival_ticket)
		return (queue_pop(&coder->left->queue, &out),
			queue_pop(&coder->right->queue, &out),
			coder->right->held = true,
			coder->left->held = true,
			unlock_dongles(coder), OK);
	unlock_dongles(coder);
	return (RETRY_DONGLE_AQUISION);
}
