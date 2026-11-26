/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_start.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: austimen <austimen@student.42wolfsburg.de  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 17:22:32 by austimen          #+#    #+#             */
/*   Updated: 2026/11/23 20:56:08 by austimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static void	stop_sim(t_sim *sim)
{
	pthread_mutex_lock(&sim->state_mutex);
	sim->stopped = 1;
	pthread_mutex_unlock(&sim->state_mutex);
	pthread_mutex_lock(&sim->queue_mutex);
	pthread_cond_broadcast(&sim->queue_cond);
	pthread_mutex_unlock(&sim->queue_mutex);
}

static int	create_coder_threads(t_sim *sim)
{
	int	created;
	int	i;

	created = 0;
	while (created < sim->args.number_of_coders)
	{
		if (pthread_create(&sim->coders[created].thread, NULL,
				coder_routine, &sim->coders[created]) != 0)
		{
			stop_sim(sim);
			i = 0;
			while (i < created)
				pthread_join(sim->coders[i++].thread, NULL);
			pthread_join(sim->monitor_thread, NULL);
			return (1);
		}
		created++;
	}
	return (0);
}

int	start_sim(t_sim *sim)
{
	int	i;

	sim->start_time = get_time_ms();
	i = 0;
	while (i < sim->args.number_of_coders)
		sim->coders[i++].last_compile_start = sim->start_time;
	if (pthread_create(&sim->monitor_thread, NULL, monitor_routine, sim) != 0)
		return (1);
	if (create_coder_threads(sim))
		return (1);
	i = 0;
	while (i < sim->args.number_of_coders)
		pthread_join(sim->coders[i++].thread, NULL);
	pthread_join(sim->monitor_thread, NULL);
	printf("%5lld × end\n", get_time_ms() - sim->start_time);
	return (0);
}
