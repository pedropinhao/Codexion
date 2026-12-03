/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 00:00:00 by psilva-p          #+#    #+#             */
/*   Updated: 2026/12/01 00:00:00 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODER_H
# define CODER_H

# include "types.h"

void		init_coder(int id, t_coder *coder, t_sim *simulation);
void		init_coders(t_sim *simulation);
t_status	compile(t_coder *coder);
t_status	refactor(t_coder *coder);
t_status	debug(t_coder *coder);
void		*coder_routine(void *argument);
void		lone_coder_routine(t_coder *coder);

#endif
