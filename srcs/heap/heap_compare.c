/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_compare.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:23:36 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/25 16:25:32 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap/heap.h"

bool	fifo_compare(const t_request *first, const t_request *second)
{
	if (first->arrival_ticket < second->arrival_ticket)
		return (true);
	return (false);
}

bool	edf_compare(const t_request *first, const t_request *second)
{
	if (first->deadline < second->deadline)
		return (true);
	if (first->deadline == second->deadline)
		if (first->id < second->id)
			return (true);
	return (false);
}
