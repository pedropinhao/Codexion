/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lone_coder.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 22:49:39 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/19 06:11:28 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coder/coder.h"
#include "logging/logging.h"
#include "simulation/simulation.h"
#include "time/time.h"

/**
 * @brief Holds the sole dongle until the monitor stops a one-coder run.
 * @param coder The only coder in the simulation.
 */
void	lone_coder_routine(t_coder *coder)
{
	pthread_mutex_lock(&coder->left->mutex);
	coder->left->held = true;
	pthread_mutex_unlock(&coder->left->mutex);
	log_state(coder->sim, coder->id, "has taken a dongle");
	while (!simulation_is_stopped(coder->sim))
		sleep_function(coder->sim, 1);
}
