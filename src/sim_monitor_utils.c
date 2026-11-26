/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_monitor_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: austimen <austimen@student.42wolfsburg.de  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 11:56:03 by austimen          #+#    #+#             */
/*   Updated: 2026/11/06 11:56:14 by austimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

void	wake_waiters(t_sim *sim)
{
	pthread_mutex_lock(&sim->queue_mutex);
	pthread_cond_broadcast(&sim->queue_cond);
	pthread_mutex_unlock(&sim->queue_mutex);
}
