/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compile.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:10:00 by psilva-p          #+#    #+#             */
/*   Updated: 2026/12/01 19:10:00 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coder/coder.h"
#include "dongle/dongle.h"
#include "logging/logging.h"
#include "simulation/simulation.h"
#include "time/time.h"

static t_status	release_after_stop(t_coder *coder)
{
	t_status	status;

	status = release_dongles(coder, coder->sim->config.dongle_cooldown);
	if (status != OK)
		return (status);
	return (SIM_STOPPED);
}

static void	log_compile_start(t_coder *coder)
{
	pthread_mutex_lock(&coder->sim->state_mutex);
	coder->last_compile_ms = get_time();
	pthread_mutex_unlock(&coder->sim->state_mutex);
	log_state(coder->sim, coder->id, "has taken a dongle");
	log_state(coder->sim, coder->id, "has taken a dongle");
	log_state(coder->sim, coder->id, "is compiling");
}

static t_status	finish_compile(t_coder *coder, t_status sleep_status)
{
	t_status	status;

	status = release_dongles(coder, coder->sim->config.dongle_cooldown);
	if (status != OK)
		return (status);
	if (sleep_status != OK)
	{
		if (sleep_status != SIM_STOPPED)
			simulation_error_setter(coder->sim, sleep_status);
		return (sleep_status);
	}
	pthread_mutex_lock(&coder->sim->state_mutex);
	coder->compiles++;
	pthread_mutex_unlock(&coder->sim->state_mutex);
	return (OK);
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
		return (release_after_stop(coder));
	log_compile_start(coder);
	status = sleep_function(coder->sim, coder->sim->config.time_to_compile);
	return (finish_compile(coder, status));
}
