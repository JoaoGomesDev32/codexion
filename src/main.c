/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaog <joaog@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:23:34 by joaog             #+#    #+#             */
/*   Updated: 2026/12/13 11:28:32 by joaog            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_config	config;

	if (parse_args(argc, argv, &config))
		return (1);
	printf("coders=%d burnout=%1d compile=%1d debug=%1d refactor=%1d\n",
		config.number_of_coders, config.time_to_burnout,
		config.time_to_compile, config.time_to_debug,
		config.time_to_refactor);
	printf("compiles=%d cooldown=%1d scheduler=%d\n",
		config.number_of_compiles_required, config.dongle_cooldown,
		config.scheduler);
	return (0);
}
