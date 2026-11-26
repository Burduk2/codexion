/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_cleanup.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: austimen <austimen@student.42wolfsburg.de  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 10:12:22 by austimen          #+#    #+#             */
/*   Updated: 2026/11/06 13:22:21 by austimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

int	cleanup_sim(t_sim *sim)
{
	int	i;
	int	error;

	error = 0;
	i = 0;
	while (i < sim->args.number_of_coders)
	{
		if (pthread_mutex_destroy(&sim->dongles[i].mutex) != 0)
			error = 1;
		i++;
	}
	if (pthread_mutex_destroy(&sim->state_mutex) != 0)
		error = 1;
	if (pthread_mutex_destroy(&sim->log_mutex) != 0)
		error = 1;
	if (pthread_mutex_destroy(&sim->queue_mutex) != 0)
		error = 1;
	if (pthread_cond_destroy(&sim->queue_cond) != 0)
		error = 1;
	free(sim->requests);
	free(sim->dongles);
	free(sim->coders);
	return (error);
}
