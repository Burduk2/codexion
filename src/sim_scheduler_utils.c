/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_scheduler_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: austimen <austimen@student.42wolfsburg.de  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 17:52:15 by austimen          #+#    #+#             */
/*   Updated: 2026/11/19 21:56:18 by austimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static void	refresh_dongles(t_sim *sim)
{
	int			i;
	long long	now;

	now = get_time_ms();
	i = 0;
	while (i < sim->args.number_of_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		if (!sim->dongles[i].available && sim->dongles[i].available_at > 0
			&& now >= sim->dongles[i].available_at)
		{
			sim->dongles[i].available = 1;
			sim->dongles[i].available_at = 0;
		}
		pthread_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
}

static int	request_before(t_request a, t_request b, int fifo)
{
	if (fifo || a.deadline == b.deadline)
		return (0);
	return (a.deadline < b.deadline);
}

static void	take_dongles(t_coder *coder, int left, int right, int request_index)
{
	t_sim	*sim;

	sim = coder->sim;
	sim->dongles[left].available = 0;
	sim->dongles[right].available = 0;
	sim->dongles[left].available_at = 0;
	sim->dongles[right].available_at = 0;
	coder->request_granted = 1;
	while (request_index + 1 < sim->request_count)
	{
		sim->requests[request_index] = sim->requests[request_index + 1];
		request_index++;
	}
	sim->request_count--;
	log_status(coder, "has taken a dongle");
	log_status(coder, "has taken a dongle");
	pthread_cond_broadcast(&sim->queue_cond);
}

// gotta pass uninitialized left, right cause fucking norminette
static int	get_best_index(t_sim *sim, int left, int right)
{
	int			i;
	int			best_index;
	int			available;
	t_request	request;
	t_coder		*coder;

	best_index = -1;
	i = 0;
	while (i < sim->request_count)
	{
		request = sim->requests[i];
		coder = request.coder;
		left = coder->id - 1;
		right = coder->id % sim->args.number_of_coders;
		lock_dongles(sim, left, right);
		available = (sim->dongles[left].available
				&& sim->dongles[right].available);
		unlock_dongles(sim, left, right);
		if (available && (best_index == -1
				|| request_before(request, sim->requests[best_index],
					sim->args.is_fifo_scheduler)))
			best_index = i;
		i++;
	}
	return (best_index);
}

void	scheduler_dispatch(t_sim *sim)
{
	t_request	request;
	t_coder		*coder;
	int			left;
	int			right;
	int			best_index;

	while (sim->request_count > 0 && !sim_stopped(sim))
	{
		refresh_dongles(sim);
		best_index = get_best_index(sim, left, right);
		if (best_index == -1)
			return ;
		request = sim->requests[best_index];
		coder = request.coder;
		left = coder->id - 1;
		right = coder->id % sim->args.number_of_coders;
		lock_dongles(sim, left, right);
		take_dongles(coder, left, right, best_index);
		unlock_dongles(sim, left, right);
	}
}
