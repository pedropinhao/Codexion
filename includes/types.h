/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psilva-p <psilva-p@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/26 19:31:48 by psilva-p          #+#    #+#             */
/*   Updated: 2026/11/30 17:35:06 by psilva-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

# include <stdbool.h>
# include <pthread.h>

# define FT_SCHED_EDF 6644838
# define FT_SCHED_FIFO 1718183535

typedef struct s_sim	t_sim;

typedef enum e_status
{
	OK = 0,
	ERROR_NON_INT = 1,
	ERROR_OVERFLOW = 2,
	ERROR_SCHEDULER = 3,
	ERROR_SIGNED_INT = 4,
	ERROR_EMPTY_ARG = 5,
	ERROR_NULL_POINTER = 6,
	ERROR_INVALID_TYPE = 7,
	ERROR_INVALID_SCHEDULER = 8,
	ERROR_INVALID_ARG_COUNT = 9,
	ERROR_NO_CODER = 10,
	ERROR_MALLOC = 11,
	ERROR_CLOCK = 12,
	ERROR_MONITOR_THREAD = 13,
	ERROR_JOINING_THREADS = 14,
	ERROR_MUTEX_INIT = 15,
	ERROR_COND_INIT = 16,
	ERROR_CODER_THREAD = 17,
	ERROR_SLEEP = 18,
	DONGLE_BUSY = 19,
	DONGLE_COOLING = 20,
	SIM_STOPPED = 21,
	BURNOUT_DETECTED = 22,
	SIM_COMPLETED = 23,
	ERROR_HEAP_QUEUE = 24,
	RETRY_DONGLE_AQUISION = 25,
	ERROR_COND_WAIT = 26,
	ERROR_COND_BROADCAST = 27,
}	t_status;

typedef enum e_parser_type
{
	FT_INT,
	FT_SCHEDULER,
}	t_type;

typedef struct s_config
{
	int	number_of_coders;
	int	time_to_burnout;
	int	time_to_compile;
	int	time_to_debug;
	int	time_to_refactor;
	int	number_of_compiles_required;
	int	dongle_cooldown;
	int	scheduler;
}	t_config;

typedef struct s_request
{
	long	deadline;
	int		arrival_ticket;
	int		id;
}	t_request;

typedef struct s_heap
{
	t_request	requests[2];
	int			size;
	bool		(*compare)(const t_request *first, const t_request *second);
}	t_heap;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	t_heap			queue;
	long			ready_at_ms;
	bool			held;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	t_sim			*sim;
	t_dongle		*left;
	t_dongle		*right;
	pthread_t		thread;
	int				compiles;
	long			last_compile_ms;
}	t_coder;

typedef struct s_sim
{
	t_config		config;
	long			started_ms;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_t		monitor_thread;
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	state_mutex;
	pthread_cond_t	start_cond;
	bool			stopped;
	bool			started;
	bool			monitor_created;
	int				ticket;
	t_status		thread_error;
}	t_sim;

#endif
