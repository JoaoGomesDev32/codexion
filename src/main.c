/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaog <joaog@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:23:34 by joaog             #+#    #+#             */
/*   Updated: 2026/12/30 09:40:02 by joaog            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_config	config;
	t_data		data;

	if (parse_args(argc, argv, &config))
		return (1);
	if (init_data(&data, &config))
		return (1);
	if (init_coders(&data))
	{
		destroy_data(&data);
		return (1);
	}
	if (init_dongles(&data))
	{
		destroy_data(&data);
		return (1);
	}
	printf("Codexion initialized successfully!\n");
	destroy_data(&data);
	return (0);
}
