/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: austimen <austimen@student.42wolfsburg.de  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 20:18:03 by austimen          #+#    #+#             */
/*   Updated: 2026/11/23 20:59:41 by austimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

void	print_err(char *text)
{
	printf("\033[31mError: %s\033[0m\n", text);
}

long long	get_time_ms(void)
{
	struct timespec	ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ((long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}

int	sim_stopped(t_sim *sim)
{
	int	stopped;

	pthread_mutex_lock(&sim->state_mutex);
	stopped = sim->stopped;
	pthread_mutex_unlock(&sim->state_mutex);
	return (stopped);
}

void	log_status(t_coder *coder, char *status)
{
	const char	*colors[10] = {
		"\033[91m", "\033[92m", "\033[93m", "\033[94m", "\033[95m",
		"\033[96m", "\033[97m", "\033[38;5;213m", "\033[38;5;117m",
		"\033[38;5;150m"
	};
	t_sim		*sim;
	long long	elapsed;
	int			compile_count;

	sim = coder->sim;
	pthread_mutex_lock(&sim->state_mutex);
	compile_count = coder->compile_count;
	pthread_mutex_unlock(&sim->state_mutex);
	pthread_mutex_lock(&sim->log_mutex);
	elapsed = get_time_ms() - sim->start_time;
	printf("%5lld │ %s%d %s \033[0m[%d]\n",
		elapsed, colors[coder->id % 10], coder->id, status, compile_count);
	pthread_mutex_unlock(&sim->log_mutex);
}

void	ms_sleep(t_coder *coder, int duration)
{
	long long	start;

	start = get_time_ms();
	while (!sim_stopped(coder->sim))
	{
		if (get_time_ms() - start >= duration)
			break ;
		usleep(1000);
	}
}
