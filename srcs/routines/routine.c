/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 22:59:41 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/28 21:22:14 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "routines/routines.h"
#include "types.h"
#include "utils/utils.h"

/**
 * @brief Checks whether this coder has reached its compile target.
 * @param coder Coder whose completed compile count is checked.
 * @return Nonzero if the target is reached, otherwise zero.
 */
static int	coder_reached_compile_target(t_coder *coder)
{
	int	reached;

	pthread_mutex_lock(&coder->sim->state_mutex);
	reached = coder->compiles
		>= coder->sim->config.number_of_compiles_required;
	pthread_mutex_unlock(&coder->sim->state_mutex);
	return (reached);
}

/**
 * @brief Acquires both dongles, compiles, and records the compile.
 * @param coder Coder performing the compile.
 * @return OK on completion, or a wait, stop, or timing error.
 */
t_status	compile(t_coder *coder)
{
	t_status	status;

	status = wait_for_dongles(coder);
	if (status != OK)
		return (status);
	if (simulation_is_stopped(coder->sim))
		return (release_dongles(coder, coder->sim->config.dongle_cooldown),
			SIM_STOPPED);
	pthread_mutex_lock(&coder->sim->state_mutex);
	coder->last_compile_ms = get_time();
	pthread_mutex_unlock(&coder->sim->state_mutex);
	log_state(coder->sim, coder->id, "has taken a dongle");
	log_state(coder->sim, coder->id, "has taken a dongle");
	log_state(coder->sim, coder->id, "is compiling");
	status = sleep_function(coder->sim, coder->sim->config.time_to_compile);
	release_dongles(coder, coder->sim->config.dongle_cooldown);
	if (status != OK)
		return (status);
	pthread_mutex_lock(&coder->sim->state_mutex);
	coder->compiles++;
	pthread_mutex_unlock(&coder->sim->state_mutex);
	return (OK);
}

/**
 * @brief Logs and performs the coder's refactoring phase.
 * @param coder Coder performing the refactoring.
 * @return OK when the phase ends, or a stop/clock error.
 */
t_status	refactor(t_coder *coder)
{
	if (simulation_is_stopped(coder->sim))
		return (SIM_STOPPED);
	log_state(coder->sim, coder->id, "is refactoring");
	return (sleep_function(coder->sim, coder->sim->config.time_to_refactor));
}

/**
 * @brief Logs and performs the coder's debugging phase.
 * @param coder Coder performing the debugging.
 * @return OK when the phase ends, or a stop/clock error.
 */
t_status	debug(t_coder *coder)
{
	if (simulation_is_stopped(coder->sim))
		return (SIM_STOPPED);
	log_state(coder->sim, coder->id, "is debugging");
	return (sleep_function(coder->sim, coder->sim->config.time_to_debug));
}

/**
 * @brief Runs a coder's compile, debug, and refactor cycle in its thread.
 * @param argument Pointer to the coder assigned to this thread.
 * @return NULL when the coder thread exits.
 */
void	*coder_routine(void *argument)
{
	t_coder		*coder;

	coder = (t_coder *)argument;
	if (coder->sim->config.number_of_coders == 1)
		return (lone_coder_routine(coder), NULL);
	while (!simulation_is_stopped(coder->sim)
		&& !coder_reached_compile_target(coder))
	{
		if (compile(coder) != OK)
			break ;
		if (debug(coder) != OK)
			break ;
		if (refactor(coder) != OK)
			break ;
	}
	return (NULL);
}
