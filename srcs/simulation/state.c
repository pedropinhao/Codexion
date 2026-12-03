/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 23:41:16 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/19 06:13:08 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dongle/dongle.h"
#include "simulation/simulation.h"

/**
 * @brief Reads the stop flag while holding the state mutex.
 * @param simulation Simulation whose stop state is read.
 * @return Nonzero if stopped, otherwise zero.
 */
int	simulation_is_stopped(t_sim *simulation)
{
	int	stopped;

	pthread_mutex_lock(&simulation->state_mutex);
	stopped = simulation->stopped;
	pthread_mutex_unlock(&simulation->state_mutex);
	return (stopped);
}

/**
 * @brief Sets the shared stop flag while holding the state mutex.
 * @param simulation Simulation to stop.
 */
void	simulation_stop_setter(t_sim *simulation)
{
	t_status	status;

	pthread_mutex_lock(&simulation->state_mutex);
	simulation->stopped = true;
	if (pthread_cond_broadcast(&simulation->start_cond)
		&& simulation->thread_error == OK)
		simulation->thread_error = ERROR_COND_BROADCAST;
	pthread_mutex_unlock(&simulation->state_mutex);
	status = wake_dongles(simulation);
	if (status != OK)
	{
		pthread_mutex_lock(&simulation->state_mutex);
		if (simulation->thread_error == OK)
			simulation->thread_error = status;
		pthread_mutex_unlock(&simulation->state_mutex);
	}
}

void	simulation_error_setter(t_sim *simulation, t_status error)
{
	pthread_mutex_lock(&simulation->state_mutex);
	if (simulation->thread_error == OK)
		simulation->thread_error = error;
	pthread_mutex_unlock(&simulation->state_mutex);
	simulation_stop_setter(simulation);
}

static void	wait_for_start_signal(t_sim *simulation)
{
	while (!simulation->started && !simulation->stopped)
	{
		if (pthread_cond_wait(&simulation->start_cond,
				&simulation->state_mutex))
		{
			simulation->thread_error = ERROR_COND_WAIT;
			simulation->stopped = true;
			pthread_cond_broadcast(&simulation->start_cond);
			break ;
		}
	}
}

/**
 * @brief Waits until startup is released or the simulation is stopped.
 * @param simulation Simulation whose start signal is awaited.
 * @return OK when startup is released, otherwise a stop or condition error.
 */
t_status	simulation_wait_for_start(t_sim *simulation)
{
	t_status	status;

	pthread_mutex_lock(&simulation->state_mutex);
	wait_for_start_signal(simulation);
	status = OK;
	if (simulation->thread_error != OK)
		status = simulation->thread_error;
	else if (simulation->stopped)
		status = SIM_STOPPED;
	pthread_mutex_unlock(&simulation->state_mutex);
	return (status);
}
