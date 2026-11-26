/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: austimen <austimen@student.42wolfsburg.de  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 20:15:51 by austimen          #+#    #+#             */
/*   Updated: 2026/11/23 19:56:48 by austimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAIN_H
# define MAIN_H

# include <stdio.h>
# include <stdlib.h>
# include <stddef.h>
# include <limits.h>
# include <string.h>
# include <pthread.h>
# include <unistd.h>

void		print_err(char *text);
long long	get_time_ms(void);

typedef struct s_args
{
	int		number_of_coders;
	int		time_to_burnout;
	int		time_to_compile;
	int		time_to_debug;
	int		time_to_refactor;
	int		number_of_compiles_required;
	int		dongle_cooldown;
	short	is_fifo_scheduler;
}	t_args;

int			parse_args(t_args *args, char *argv[]);

// sim

typedef struct s_coder
{
	int				id;
	int				compile_count;
	long long		last_compile_start;
	long long		request_time;
	long long		deadline;
	pthread_t		thread;
	int				request_granted;
	struct s_sim	*sim;
}	t_coder;

typedef struct s_dongle
{
	int				id;
	int				available;
	long long		available_at;
	pthread_mutex_t	mutex;
}	t_dongle;

typedef struct s_request
{
	t_coder				*coder;
	long long			arrival_time;
	long long			deadline;
}	t_request;

typedef struct s_sim
{
	t_args			args;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_t		monitor_thread;
	pthread_mutex_t	state_mutex;
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	queue_mutex;
	pthread_cond_t	queue_cond;
	long long		start_time;
	int				stopped;
	int				finished;
	t_request		*requests;
	int				request_count;
}	t_sim;

int			init_sim(t_sim *sim, t_args *args);
int			start_sim(t_sim *sim);
int			cleanup_sim(t_sim *sim);

int			sim_stopped(t_sim *sim);
void		log_status(t_coder *coder, char *status);
void		ms_sleep(t_coder *coder, int duration);

void		*monitor_routine(void *arg);
void		wake_waiters(t_sim *sim);

void		*coder_routine(void *arg);

int			request_dongles(t_coder *coder);
void		scheduler_release(t_coder *coder);

void		scheduler_dispatch(t_sim *sim);
void		lock_dongles(t_sim *sim, int left, int right);
void		unlock_dongles(t_sim *sim, int left, int right);

#endif
