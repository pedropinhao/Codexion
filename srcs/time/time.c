/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 16:10:38 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/19 06:13:24 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "simulation/simulation.h"
#include "time/time.h"
#include <sys/time.h>
#include <unistd.h>

/**
 * @brief Gets the wall-clock time in milliseconds.
 * @return Milliseconds since the Unix epoch, or -1 on clock failure.
 */
long	get_time(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL))
		return (-1);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

/**
 * @brief Sleeps for a duration while checking for stop and clock errors.
 * @param simulation Simulation whose stop flag is checked.
 * @param duration_ms Requested sleep duration in milliseconds.
 * @return OK when elapsed, SIM_STOPPED on shutdown, or ERROR_CLOCK.
 */
t_status	sleep_function(t_sim *simulation, long duration_ms)
{
	long	start_ms;
	long	target_ms;
	long	now_ms;

	start_ms = get_time();
	if (start_ms < -1)
		return (ERROR_CLOCK);
	target_ms = start_ms + duration_ms;
	while (1)
	{
		if (simulation_is_stopped(simulation))
			return (SIM_STOPPED);
		now_ms = get_time();
		if (now_ms == -1)
			return (ERROR_CLOCK);
		if (now_ms >= target_ms)
			return (OK);
		usleep(100);
	}
}
