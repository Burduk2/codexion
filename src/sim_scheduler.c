/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_scheduler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: austimen <austimen@student.42wolfsburg.de  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 17:39:29 by austimen          #+#    #+#             */
/*   Updated: 2026/11/20 10:35:45 by austimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static int	scheduler_submit(t_coder *coder)
{
	t_sim		*sim;
	t_request	request;

	sim = coder->sim;
	request.coder = coder;
	request.arrival_time = get_time_ms();
	pthread_mutex_lock(&sim->state_mutex);
	request.deadline = coder->last_compile_start + sim->args.time_to_burnout;
	pthread_mutex_unlock(&sim->state_mutex);
	coder->request_time = request.arrival_time;
	coder->deadline = request.deadline;
	coder->request_granted = 0;
	if (sim->request_count >= sim->args.number_of_coders)
		return (1);
	sim->requests[sim->request_count++] = request;
	scheduler_dispatch(sim);
	return (0);
}

void	scheduler_release(t_coder *coder)
{
	t_sim		*sim;
	int			left;
	int			right;
	long long	cooldown_end;

	sim = coder->sim;
	left = coder->id - 1;
	right = coder->id % sim->args.number_of_coders;
	cooldown_end = get_time_ms() + sim->args.dongle_cooldown;
	pthread_mutex_lock(&sim->queue_mutex);
	lock_dongles(sim, left, right);
	sim->dongles[left].available = 0;
	sim->dongles[left].available_at = cooldown_end;
	sim->dongles[right].available = 0;
	sim->dongles[right].available_at = cooldown_end;
	unlock_dongles(sim, left, right);
	scheduler_dispatch(sim);
	pthread_mutex_unlock(&sim->queue_mutex);
}

int	request_dongles(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	pthread_mutex_lock(&sim->queue_mutex);
	if (sim_stopped(sim))
	{
		pthread_mutex_unlock(&sim->queue_mutex);
		return (1);
	}
	if (scheduler_submit(coder) != 0)
	{
		pthread_mutex_unlock(&sim->queue_mutex);
		return (1);
	}
	while (!coder->request_granted && !sim_stopped(sim))
		pthread_cond_wait(&sim->queue_cond, &sim->queue_mutex);
	if (sim_stopped(sim) && !coder->request_granted)
	{
		pthread_mutex_unlock(&sim->queue_mutex);
		return (1);
	}
	pthread_mutex_unlock(&sim->queue_mutex);
	return (0);
}

void	lock_dongles(t_sim *sim, int left, int right)
{
	if (left == right)
	{
		pthread_mutex_lock(&sim->dongles[left].mutex);
	}
	else if (left < right)
	{
		pthread_mutex_lock(&sim->dongles[left].mutex);
		pthread_mutex_lock(&sim->dongles[right].mutex);
	}
	else
	{
		pthread_mutex_lock(&sim->dongles[right].mutex);
		pthread_mutex_lock(&sim->dongles[left].mutex);
	}
}

void	unlock_dongles(t_sim *sim, int left, int right)
{
	if (left == right)
		pthread_mutex_unlock(&sim->dongles[left].mutex);
	else
	{
		pthread_mutex_unlock(&sim->dongles[left].mutex);
		pthread_mutex_unlock(&sim->dongles[right].mutex);
	}
}
