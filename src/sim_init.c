/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: austimen <austimen@student.42wolfsburg.de  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 17:03:23 by austimen          #+#    #+#             */
/*   Updated: 2026/11/23 19:56:54 by austimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

#define RESET ""
// init only non zero fields cause memset
static int	create_coder_and_dongle(t_sim *sim, int i)
{
	sim->coders[i].id = i + 1;
	sim->coders[i].sim = sim;
	sim->dongles[i].id = i;
	sim->dongles[i].available = 1;
	if (pthread_mutex_init(&sim->dongles[i].mutex, NULL) != 0)
		return (1);
	return (0);
}

int	init_sim(t_sim *sim, t_args *args)
{
	int	i;

	memset(sim, 0, sizeof(t_sim));
	sim->args = *args;
	sim->coders = malloc(sizeof(t_coder) * args->number_of_coders);
	sim->dongles = malloc(sizeof(t_dongle) * args->number_of_coders);
	if (!sim->coders || !sim->dongles)
		return (1);
	i = 0;
	while (i < args->number_of_coders)
	{
		if (create_coder_and_dongle(sim, i++))
			return (1);
	}
	sim->requests = malloc(sizeof(t_request) * args->number_of_coders);
	if (!sim->requests)
		return (1);
	if (pthread_mutex_init(&sim->state_mutex, NULL) != 0
		|| pthread_mutex_init(&sim->log_mutex, NULL) != 0
		|| pthread_mutex_init(&sim->queue_mutex, NULL) != 0
		|| pthread_cond_init(&sim->queue_cond, NULL) != 0)
		return (1);
	return (0);
}
