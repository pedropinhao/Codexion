/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_dongles.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/01 12:19:12 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/26 17:13:04 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap/heap.h"
#include "init/init.h"
#include "types.h"
#include "utils/utils.h"
#include <pthread.h>

/**
 * @brief Initializes a dongle's synchronization objects and request heap.
 * @param dongle Dongle record to initialize.
 * @param scheduler Selected FIFO or EDF policy.
 * @return OK or an error from mutex, condition-variable, or heap setup.
 */
t_status	init_dongle(t_dongle *dongle, int scheduler)
{
	if (pthread_mutex_init(&dongle->mutex, NULL))
		return (ERROR_MUTEX_INIT);
	if (pthread_cond_init(&dongle->cond, NULL))
		return (pthread_mutex_destroy(&dongle->mutex), ERROR_COND_INIT);
	if (scheduler == FT_SCHED_EDF)
		if (init_queue(&dongle->queue, edf_compare) != OK)
			return (pthread_cond_destroy(&dongle->cond),
				pthread_mutex_destroy(&dongle->mutex), ERROR_MALLOC);
	if (scheduler == FT_SCHED_FIFO)
		if (init_queue(&dongle->queue, fifo_compare) != OK)
			return (pthread_cond_destroy(&dongle->cond),
				pthread_mutex_destroy(&dongle->mutex), ERROR_MALLOC);
	dongle->ready_at_ms = 0;
	dongle->held = 0;
	return (OK);
}

/**
 * @brief Initializes all dongles, cleaning up earlier ones on failure.
 * @param simulation Simulation whose dongles are initialized.
 * @return OK or the first dongle initialization error.
 */
t_status	init_dongles(t_sim *simulation)
{
	int			i;
	t_status	status;

	i = -1;
	while (++i < simulation->config.number_of_coders)
	{
		status = init_dongle(&simulation->dongles[i],
				simulation->config.scheduler);
		if (status != OK)
			return (destroy_dongles(simulation, i), status);
	}
	return (OK);
}
