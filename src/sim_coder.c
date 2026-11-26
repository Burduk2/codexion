/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_coder.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: austimen <austimen@student.42wolfsburg.de  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 17:38:33 by austimen          #+#    #+#             */
/*   Updated: 2026/11/23 20:49:50 by austimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static int	coder_cycle(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	if (sim->args.number_of_coders == 1 || request_dongles(coder) != 0)
		return (1);
	if (sim_stopped(sim))
		return (scheduler_release(coder), 1);
	log_status(coder, "is compiling");
	pthread_mutex_lock(&sim->state_mutex);
	coder->last_compile_start = get_time_ms();
	pthread_mutex_unlock(&sim->state_mutex);
	ms_sleep(coder, sim->args.time_to_compile);
	scheduler_release(coder);
	if (sim_stopped(sim))
		return (1);
	log_status(coder, "is debugging");
	ms_sleep(coder, sim->args.time_to_debug);
	if (sim_stopped(sim))
		return (1);
	log_status(coder, "is refactoring");
	ms_sleep(coder, sim->args.time_to_refactor);
	if (sim_stopped(sim))
		return (1);
	pthread_mutex_lock(&sim->state_mutex);
	return (coder->compile_count++, pthread_mutex_unlock(&sim->state_mutex), 0);
}

static int	coder_finished(t_coder *coder)
{
	int	finished;

	pthread_mutex_lock(&coder->sim->state_mutex);
	finished = (coder->compile_count
			>= coder->sim->args.number_of_compiles_required);
	pthread_mutex_unlock(&coder->sim->state_mutex);
	if (finished)
		log_status(coder, "is --- FINISHED ---");
	return (finished);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (1)
	{
		if (coder_finished(coder))
			break ;
		if (sim_stopped(coder->sim))
			break ;
		if (coder_cycle(coder) != 0)
			break ;
	}
	return (NULL);
}
