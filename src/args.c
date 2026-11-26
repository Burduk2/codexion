/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: austimen <austimen@student.42wolfsburg.de  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 20:32:47 by austimen          #+#    #+#             */
/*   Updated: 2026/11/20 10:43:00 by austimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
 * args: 1:number_of_coders 2:time_to_burnout 3:time_to_compile 4:time_to_debug
         5:time_to_refactor 6:number_of_compiles_required
		 7:dongle_cooldown 8:scheduler
 *
 */

#include "main.h"

static int	args_atoi(const char *str, int *error)
{
	int		i;
	int		sign;
	long	result;

	if (!str || *str == '\0')
		return (0);
	i = 0;
	sign = 1;
	result = 0;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		i++;
	}
	if (str[i] != '\0')
		return (*error += 1, 0);
	if (result * sign > INT_MAX || result * sign < INT_MIN)
		return (*error += 1, 0);
	return ((int)(result * sign));
}

int	parse_args(t_args *args, char *argv[])
{
	int		err;

	err = 0;
	args->number_of_coders = args_atoi(argv[1], &err);
	args->time_to_burnout = args_atoi(argv[2], &err);
	args->time_to_compile = args_atoi(argv[3], &err);
	args->time_to_debug = args_atoi(argv[4], &err);
	args->time_to_refactor = args_atoi(argv[5], &err);
	args->number_of_compiles_required = args_atoi(argv[6], &err);
	args->dongle_cooldown = args_atoi(argv[7], &err);
	if (strcmp(argv[8], "fifo") == 0)
		args->is_fifo_scheduler = 1;
	else if (strcmp(argv[8], "edf") == 0)
		args->is_fifo_scheduler = 0;
	else
		err += 1;
	if (args->number_of_coders <= 0 || args->time_to_burnout < 0
		|| args->time_to_compile < 0 || args->time_to_debug < 0
		|| args->time_to_refactor < 0 || args->number_of_compiles_required <= 0
		|| args->dongle_cooldown < 0)
		err += 1;
	return (err);
}
