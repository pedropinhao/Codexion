/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 00:00:00 by psilva-p          #+#    #+#             */
/*   Updated: 2026/12/01 00:00:00 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DONGLE_H
# define DONGLE_H

# include "types.h"

t_status	init_dongle(t_dongle *dongle, int scheduler);
t_status	init_dongles(t_sim *simulation);
void		destroy_dongles(t_sim *simulation, int number_dongles);
t_status	wait_for_dongles(t_coder *coder);
t_status	release_dongles(t_coder *coder, long cooldown);
t_status	take_dongles(t_coder *coder, t_request *request);
void		init_request(t_coder *coder, t_request *request);
void		lock_dongles(t_coder *coder);
void		unlock_dongles(t_coder *coder);
t_status	wait_on_dongle(t_dongle *dongle, long ready_at_ms);
t_status	notify_dongle(t_dongle *dongle);
t_status	wake_dongles(t_sim *simulation);
t_status	wait_for_blocking_dongle(t_dongle *left, t_dongle *right,
				t_request *request, long now_ms);
int			request_is_ready(t_dongle *dongle, t_request *request,
				long now_ms);

#endif
