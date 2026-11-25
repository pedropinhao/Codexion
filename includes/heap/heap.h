/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:37:55 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/24 23:28:18 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEAP_H
# define HEAP_H

# include "types.h"

void		swap(t_request *first, t_request *second);
void		shift_up(t_heap *queue, int idx);
void		shift_down(t_heap *queue, int idx);
t_status	queue_push(t_heap *queue, t_request new_request);
t_status	queue_pop(t_heap *queue, t_request *out);
t_status	init_queue(t_heap *queue,
		bool (*compare)(const t_request *first, const t_request *second));
bool		fifo_compare(const t_request *first, const t_request *second);
bool		edf_compare(const t_request *first, const t_request *second);

#endif
