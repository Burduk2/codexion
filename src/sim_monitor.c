/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_monitor.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: austimen <austimen@student.42wolfsburg.de  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 17:29:58 by austimen          #+#    #+#             */
/*   Updated: 2026/11/23 20:41:29 by austimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static int	all_coders_finished(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->args.number_of_coders)
	{
		if (sim->coders[i].compile_count
			< sim->args.number_of_compiles_required)
			return (0);
		i++;
	}
	return (1);
}

static int	find_burned_out_coder(t_sim *sim, long long now)
{
	int	i;

	i = 0;
	while (i < sim->args.number_of_coders)
	{
		if (sim->coders[i].compile_count < sim->args.number_of_compiles_required
			&& now - sim->coders[i].last_compile_start
			>= sim->args.time_to_burnout)
			return (i);
		i++;
	}
	return (-1);
}

static int	log_burnout(t_sim *sim)
{
	long long	now;
	int			index;

	pthread_mutex_lock(&sim->state_mutex);
	if (sim->stopped)
	{
		pthread_mutex_unlock(&sim->state_mutex);
		return (1);
	}
	now = get_time_ms();
	index = find_burned_out_coder(sim, now);
	if (index == -1)
	{
		pthread_mutex_unlock(&sim->state_mutex);
		return (0);
	}
	sim->stopped = 1;
	pthread_mutex_unlock(&sim->state_mutex);
	log_status(&sim->coders[index], "died");
	return (1);
}

static int	run_checks(t_sim *sim, int dead)
{
	pthread_mutex_lock(&sim->state_mutex);
	if (sim->stopped)
		return (pthread_mutex_unlock(&sim->state_mutex), 1);
	if (dead != -1)
	{
		pthread_mutex_unlock(&sim->state_mutex);
		if (log_burnout(sim))
			return (wake_waiters(sim), 1);
		pthread_mutex_lock(&sim->state_mutex);
		if (sim->stopped)
			return (pthread_mutex_unlock(&sim->state_mutex), 1);
	}
	if (all_coders_finished(sim))
	{
		sim->stopped = 1;
		pthread_mutex_unlock(&sim->state_mutex);
		wake_waiters(sim);
		return (1);
	}
	pthread_mutex_unlock(&sim->state_mutex);
	pthread_mutex_lock(&sim->queue_mutex);
	scheduler_dispatch(sim);
	pthread_mutex_unlock(&sim->queue_mutex);
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_sim		*sim;
	long long	now;
	int			dead;

	sim = (t_sim *)arg;
	while (1)
	{
		now = get_time_ms();
		pthread_mutex_lock(&sim->state_mutex);
		dead = find_burned_out_coder(sim, now);
		pthread_mutex_unlock(&sim->state_mutex);
		if (run_checks(sim, dead))
		{
			break ;
		}
		usleep(1000);
	}
	return (NULL);
}
