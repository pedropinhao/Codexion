/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wait.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:55:00 by psilva-p          #+#    #+#             */
/*   Updated: 2026/12/01 18:55:00 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dongle/dongle.h"

static int	request_is_head(t_dongle *dongle, t_request *request)
{
	if (dongle->queue.size == 0)
		return (0);
	return (dongle->queue.requests[0].id == request->id
		&& dongle->queue.requests[0].arrival_ticket
		== request->arrival_ticket);
}

int	request_is_ready(t_dongle *dongle, t_request *request, long now_ms)
{
	return (request_is_head(dongle, request) && !dongle->held
		&& now_ms >= dongle->ready_at_ms);
}

static long	cooldown_deadline(t_dongle *dongle, t_request *request,
		long now_ms)
{
	if (request_is_head(dongle, request) && !dongle->held
		&& now_ms < dongle->ready_at_ms)
		return (dongle->ready_at_ms);
	return (0);
}

t_status	wait_for_blocking_dongle(t_dongle *left, t_dongle *right,
		t_request *request, long now_ms)
{
	t_dongle	*blocker;
	t_dongle	*other;
	long		deadline;
	t_status	status;

	if (!request_is_ready(left, request, now_ms))
	{
		blocker = left;
		other = right;
	}
	else
	{
		blocker = right;
		other = left;
	}
	deadline = cooldown_deadline(blocker, request, now_ms);
	pthread_mutex_unlock(&other->mutex);
	status = wait_on_dongle(blocker, deadline);
	pthread_mutex_unlock(&blocker->mutex);
	return (status);
}
