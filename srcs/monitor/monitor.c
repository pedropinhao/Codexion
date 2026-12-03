/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 15:00:13 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/19 06:11:11 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "monitor/monitor.h"
#include "logging/logging.h"
#include "simulation/simulation.h"
#include "time/time.h"

/**
 * @brief Copies a coder's shared counters while holding the state mutex.
 * @param coder Coder whose state is read.
 * @param last_compile_ms Receives the last compile timestamp.
 * @param nb_compiles Receives the completed compile count.
 */
static void	data_retrieval(t_coder *coder, long *last_compile_ms,
	int *nb_compiles)
{
	pthread_mutex_lock(&coder->sim->state_mutex);
	*nb_compiles = coder->compiles;
	*last_compile_ms = coder->last_compile_ms;
	pthread_mutex_unlock(&coder->sim->state_mutex);
}

/**
 * @brief Checks whether one coder is complete or has exceeded its deadline.
 * @param simulation Simulation containing the coder.
 * @param index Zero-based coder array index.
 * @param current_time Current timestamp in milliseconds.
 * @param done Incremented when the coder has met its compile target.
 * @return BURNOUT_DETECTED if the coder missed its deadline, otherwise OK.
 */
static t_status	check_coder(t_sim *simulation, int index, long current_time,
	int *done)
{
	long	last_compile_ms;
	long	elapsed_time;
	int		nb_compiles;

	data_retrieval(&simulation->coders[index], &last_compile_ms, &nb_compiles);
	elapsed_time = current_time - last_compile_ms;
	if (nb_compiles >= simulation->config.number_of_compiles_required)
		*done += 1;
	if (elapsed_time > simulation->config.time_to_burnout)
		return (BURNOUT_DETECTED);
	return (OK);
}

/**
 * @brief Scans coder state and returns the first coder past its deadline.
 * @param simulation Simulation whose coders are checked.
 * @param now_ms Current timestamp in milliseconds.
 * @param coders_done Receives the number of coders meeting the compile target.
 * @return The first burned-out coder ID, or zero if none has burned out.
 */
static int	scan_coders(t_sim *simulation, long now_ms, int *coders_done)
{
	int	i;
	int	id;

	id = 0;
	i = -1;
	while (++i < simulation->config.number_of_coders)
		if (check_coder(simulation, i, now_ms,
				coders_done) == BURNOUT_DETECTED && id == 0)
			id = simulation->coders[i].id;
	return (id);
}

/**
 * @brief Performs one monitor pass for completion, burnout, or clock errors.
 * @param simulation Simulation being monitored.
 * @return OK to continue, or a status indicating that monitoring should stop.
 */
static t_status	monitor_pass(t_sim *simulation)
{
	long		now_ms;
	int			coders_done;
	int			burnout_coder_id;

	if (simulation_is_stopped(simulation))
		return (SIM_STOPPED);
	coders_done = 0;
	burnout_coder_id = 0;
	now_ms = get_time();
	if (now_ms < 0)
		return (simulation_stop_setter(simulation), ERROR_CLOCK);
	burnout_coder_id = scan_coders(simulation, now_ms, &coders_done);
	if (coders_done >= simulation->config.number_of_coders)
		return (simulation_stop_setter(simulation), SIM_COMPLETED);
	if (burnout_coder_id != 0)
		return (log_burnout(simulation, burnout_coder_id), BURNOUT_DETECTED);
	return (OK);
}

/**
 * @brief Monitors the simulation until it stops.
 * @param argument Pointer to the simulation passed to the monitor thread.
 * @return NULL when the monitor exits.
 */
void	*monitor_routine(void *argument)
{
	t_sim		*simulation;
	t_status	status;

	simulation = (t_sim *)argument;
	if (simulation_wait_for_start(simulation) != OK)
		return (NULL);
	status = OK;
	while (1)
	{
		status = monitor_pass(simulation);
		if (status != OK)
			return (NULL);
		sleep_function(simulation, 1);
	}
}
