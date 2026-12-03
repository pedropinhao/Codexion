/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   destroy.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 12:48:29 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/25 00:03:06 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dongle/dongle.h"
#include "simulation/simulation.h"
#include <stdlib.h>

/**
 * @brief Destroys the simulation-wide mutexes.
 * @param simulation Simulation whose mutexes are destroyed.
 */
void	destroy_mutexes(t_sim *simulation)
{
	pthread_cond_destroy(&simulation->start_cond);
	pthread_mutex_destroy(&simulation->log_mutex);
	pthread_mutex_destroy(&simulation->state_mutex);
}

/**
 * @brief Frees the coder and dongle arrays and clears their pointers.
 * @param simulation Simulation owning the arrays.
 */
void	free_arrays(t_sim *simulation)
{
	free(simulation->dongles);
	simulation->dongles = NULL;
	free(simulation->coders);
	simulation->coders = NULL;
}

/**
 * @brief Destroys synchronization objects for initialized dongles.
 * @param simulation Simulation owning the dongles.
 * @param number_dongles Number of dongles to destroy.
 */
void	destroy_dongles(t_sim *simulation, int number_dongles)
{
	int	i;

	i = 0;
	while (i < number_dongles)
	{
		pthread_cond_destroy(&simulation->dongles[i].cond);
		pthread_mutex_destroy(&simulation->dongles[i].mutex);
		i++;
	}
}

/**
 * @brief Destroys dongle resources, arrays, and simulation-wide mutexes.
 * @param simulation Initialized simulation to destroy.
 */
void	destroy_sim(t_sim *simulation)
{
	destroy_dongles(simulation, simulation->config.number_of_coders);
	free_arrays(simulation);
	destroy_mutexes(simulation);
}
