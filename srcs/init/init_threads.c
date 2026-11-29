/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_threads.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 21:34:01 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/29 00:38:35 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "init/init.h"
#include "monitor/monitor.h"
#include "routines/routines.h"
#include "types.h"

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
	return (OK);
}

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
	if (startup_status == OK
		&& pthread_join(simulation->monitor_thread, NULL))
		status = ERROR_MONITOR_THREAD;
	return (status);
}
