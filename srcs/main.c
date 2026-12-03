/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:34:06 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/29 00:22:13 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser/parser.h"
#include "simulation/simulation.h"

/**
 * @brief Runs the simulation threads and cleans up after successful joins.
 * @param simulation Initialized simulation to run.
 * @return Startup or join status from the simulation run.
 */
static t_status	run_simulation(t_sim *simulation)
{
	t_status	status;
	t_status	join_status;
	int			thread_id;

	status = init_threads(simulation, &thread_id);
	if (status != OK)
		simulation_stop_setter(simulation);
	join_status = join_threads(simulation, &thread_id, status);
	if (join_status != OK)
		return (join_status);
	destroy_sim(simulation);
	return (status);
}

/**
 * @brief Parses arguments, initializes the simulation, and runs it.
 * @param ac Number of command-line arguments.
 * @param av Program argument vector.
 * @return OK on successful completion, otherwise an error status.
 */
int	main(int ac, char **av)
{
	t_sim		simulation;
	t_status	status;

	status = init_configs(ac, av, &simulation.config);
	if (status != OK)
		return (status);
	status = init_sim(&simulation);
	if (status != OK)
		return (status);
	status = run_simulation(&simulation);
	return (status);
}
