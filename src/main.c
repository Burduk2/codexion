/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: austimen <austimen@student.42wolfsburg.de  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 20:06:22 by austimen          #+#    #+#             */
/*   Updated: 2026/11/07 12:05:32 by austimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

int	main(int argc, char *argv[])
{
	t_args	args;
	t_sim	sim;

	if (argc != 9)
		return (print_err("Wrong amount of args provided."), 1);
	if (parse_args(&args, argv))
		return (print_err("Could not parse args."), 1);
	if (init_sim(&sim, &args))
		return (print_err("Could not initialize simulation."), 1);
	if (start_sim(&sim))
	{
		cleanup_sim(&sim);
		print_err("Simulation running failed.");
		return (1);
	}
	if (cleanup_sim(&sim))
		return (print_err("Could not clean up memory."), 1);
	return (0);
}
