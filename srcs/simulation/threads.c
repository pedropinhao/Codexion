/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 21:34:01 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/29 00:38:35 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coder/coder.h"
#include "monitor/monitor.h"
#include "simulation/simulation.h"
#include "time/time.h"

static void	set_start_time(t_sim *simulation, long start_ms)
{
	int	i;

	simulation->started_ms = start_ms;
	i = 0;
	while (i < simulation->config.number_of_coders)
	{
		simulation->coders[i].last_compile_ms = start_ms;
		i++;
	}
}

static t_status	release_start_gate(t_sim *simulation)
{
	long		start_ms;
	t_status	status;

	start_ms = get_time();
	if (start_ms < 0)
		return (ERROR_CLOCK);
	status = OK;
	pthread_mutex_lock(&simulation->state_mutex);
	if (simulation->stopped)
		status = SIM_STOPPED;
	else
	{
		set_start_time(simulation, start_ms);
		simulation->started = true;
		if (pthread_cond_broadcast(&simulation->start_cond))
		{
			simulation->thread_error = ERROR_COND_BROADCAST;
			simulation->stopped = true;
			status = ERROR_COND_BROADCAST;
		}
	}
	if (simulation->thread_error != OK)
		status = simulation->thread_error;
	pthread_mutex_unlock(&simulation->state_mutex);
	return (status);
}

/**
 * @brief Starts all threads, then releases them together.
 * @param simulation Simulation containing the threads to start.
 * @param thread_id Receives the number of coder threads successfully started.
 * @return OK or a thread-creation/startup error.
 */
t_status	init_threads(t_sim	*simulation, int *thread_id)
{
	*thread_id = -1;
	while (++*thread_id < simulation->config.number_of_coders)
		if (
			pthread_create(&simulation->coders[*thread_id].thread,
				NULL,
				coder_routine,
				&simulation->coders[*thread_id])
		)
			return (ERROR_CODER_THREAD);
	if (
		pthread_create(&simulation->monitor_thread,
			NULL,
			monitor_routine,
			simulation)
	)
		return (ERROR_MONITOR_THREAD);
	simulation->monitor_created = true;
	return (release_start_gate(simulation));
}

/**
 * @brief Joins coder threads and the monitor after successful startup.
 * @param simulation Simulation containing the threads to join.
 * @param thread_id Number of successfully started coder threads.
 * @param startup_status Result returned by init_threads.
 * @return OK or an error if joining a coder or monitor thread fails.
 */
t_status	join_threads(t_sim *simulation, int *thread_id,
		t_status startup_status)
{
	int			i;
	t_status	status;

	i = *thread_id;
	status = OK;
	while (i > 0)
	{
		i--;
		if (pthread_join(simulation->coders[i].thread, NULL))
			status = ERROR_JOINING_THREADS;
	}
	if (simulation->monitor_created
		&& pthread_join(simulation->monitor_thread, NULL))
		status = ERROR_MONITOR_THREAD;
	if (startup_status == OK && status == OK)
	{
		pthread_mutex_lock(&simulation->state_mutex);
		if (simulation->thread_error != OK)
			status = simulation->thread_error;
		pthread_mutex_unlock(&simulation->state_mutex);
	}
	return (status);
}
