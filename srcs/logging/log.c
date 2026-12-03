/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 18:43:42 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/19 06:12:31 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "logging/logging.h"
#include "simulation/simulation.h"
#include "time/time.h"
#include <stdio.h>

/**
 * @brief Logs a burnout event when active and sets the stop flag.
 * @param simulation Simulation whose log and stop state are updated.
 * @param coder_id ID of the coder that burned out.
 */
void	log_burnout(t_sim *simulation, int coder_id)
{
	long	now_ms;
	long	elapsed_time_ms;

	pthread_mutex_lock(&simulation->log_mutex);
	now_ms = get_time();
	if (simulation_is_stopped(simulation) || now_ms < 0)
	{
		simulation_stop_setter(simulation);
		pthread_mutex_unlock(&simulation->log_mutex);
		return ;
	}
	elapsed_time_ms = now_ms - simulation->started_ms;
	printf("%ld %i burned out\n", elapsed_time_ms,
		coder_id);
	simulation_stop_setter(simulation);
	pthread_mutex_unlock(&simulation->log_mutex);
}

/**
 * @brief Logs a timestamped coder state when active, under the log mutex.
 * @param simulation Simulation providing the clock and log lock.
 * @param coder_id ID of the coder whose state changed.
 * @param message State text to print.
 */
void	log_state(t_sim *simulation, int coder_id, const char *message)
{
	long	now_ms;
	long	elapsed_time_ms;

	pthread_mutex_lock(&simulation->log_mutex);
	now_ms = get_time();
	if (simulation_is_stopped(simulation) || now_ms < 0)
	{
		pthread_mutex_unlock(&simulation->log_mutex);
		return ;
	}
	elapsed_time_ms = now_ms - simulation->started_ms;
	printf("%ld %d %s\n", elapsed_time_ms,
		coder_id, message);
	pthread_mutex_unlock(&simulation->log_mutex);
}
