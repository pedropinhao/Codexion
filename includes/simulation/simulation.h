/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 00:00:00 by psilva-p          #+#    #+#             */
/*   Updated: 2026/12/01 00:00:00 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIMULATION_H
# define SIMULATION_H

# include "types.h"

t_status	alloc_arrays(t_sim *simulation);
t_status	init_mutexes(t_sim *simulation);
t_status	init_sim(t_sim *simulation);
t_status	init_threads(t_sim *simulation, int *thread_id);
t_status	join_threads(t_sim *simulation, int *thread_id,
				t_status startup_status);
void		destroy_mutexes(t_sim *simulation);
void		free_arrays(t_sim *simulation);
void		destroy_sim(t_sim *simulation);
int			simulation_is_stopped(t_sim *simulation);
void		simulation_stop_setter(t_sim *simulation);
void		simulation_error_setter(t_sim *simulation, t_status error);
t_status	simulation_wait_for_start(t_sim *simulation);

#endif
