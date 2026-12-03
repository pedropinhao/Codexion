/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 18:52:00 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/29 00:00:15 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap/heap.h"
#include "dongle/dongle.h"
#include "simulation/simulation.h"
#include "time/time.h"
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
	t_status	status;

	left = coder->left;
	right = coder->right;
	lock_dongles(coder);
	now_ms = get_time();
	if (now_ms < 0)
		return (unlock_dongles(coder),
			simulation_error_setter(coder->sim, ERROR_CLOCK),
			ERROR_CLOCK);
	left->held = false;
	left->ready_at_ms = now_ms + cooldown;
	right->held = false;
	right->ready_at_ms = now_ms + cooldown;
	status = notify_dongle(left);
	if (notify_dongle(right) != OK)
		status = ERROR_COND_BROADCAST;
	unlock_dongles(coder);
	if (status != OK)
		simulation_error_setter(coder->sim, status);
	return (status);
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
