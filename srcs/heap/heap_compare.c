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

/**
 * @brief Compares requests by FIFO arrival order.
 * @param first First request to compare.
 * @param second Second request to compare.
 * @return true if first has the earlier ticket, otherwise false.
 */
bool	fifo_compare(const t_request *first, const t_request *second)
{
	if (first->arrival_ticket < second->arrival_ticket)
		return (true);
	return (false);
}

/**
 * @brief Compares requests by EDF deadline, then coder ID.
 * @param first First request to compare.
 * @param second Second request to compare.
 * @return true if first has higher priority, otherwise false.
 */
bool	edf_compare(const t_request *first, const t_request *second)
{
	if (first->deadline < second->deadline)
		return (true);
	if (first->deadline == second->deadline)
		if (first->id < second->id)
			return (true);
	return (false);
}
