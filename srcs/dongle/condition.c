/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   condition.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:55:00 by psilva-p          #+#    #+#             */
/*   Updated: 2026/12/01 18:55:00 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dongle/dongle.h"
#include "simulation/simulation.h"
#include <errno.h>

/**
 * @brief Waits on a locked dongle condition, optionally until cooldown ends.
 * @param dongle Dongle whose mutex is currently locked by the caller.
 * @param ready_at_ms Absolute wall-clock cooldown expiry, or zero to wait.
 * @return OK after a wake or timeout, otherwise ERROR_COND_WAIT.
 */
t_status	wait_on_dongle(t_dongle *dongle, long ready_at_ms)
{
	struct timespec	deadline;
	int				status;

	if (ready_at_ms > 0)
	{
		deadline.tv_sec = ready_at_ms / 1000;
		deadline.tv_nsec = (ready_at_ms % 1000) * 1000000;
		status = pthread_cond_timedwait(&dongle->cond, &dongle->mutex,
				&deadline);
		if (status == ETIMEDOUT)
			return (OK);
	}
	else
		status = pthread_cond_wait(&dongle->cond, &dongle->mutex);
	if (status != 0)
		return (ERROR_COND_WAIT);
	return (OK);
}

/**
 * @brief Broadcasts a dongle state change while its mutex is locked.
 * @param dongle Dongle whose waiters should re-check their predicates.
 * @return OK or ERROR_COND_BROADCAST.
 */
t_status	notify_dongle(t_dongle *dongle)
{
	if (pthread_cond_broadcast(&dongle->cond))
		return (ERROR_COND_BROADCAST);
	return (OK);
}

/**
 * @brief Wakes waiters on every dongle after simulation shutdown.
 * @param simulation Simulation whose waiting coders must exit.
 * @return OK or ERROR_COND_BROADCAST if any condition broadcast fails.
 */
t_status	wake_dongles(t_sim *simulation)
{
	int			i;
	t_status	status;

	i = 0;
	status = OK;
	while (i < simulation->config.number_of_coders)
	{
		pthread_mutex_lock(&simulation->dongles[i].mutex);
		if (notify_dongle(&simulation->dongles[i]) != OK)
			status = ERROR_COND_BROADCAST;
		pthread_mutex_unlock(&simulation->dongles[i].mutex);
		i++;
	}
	return (status);
}
