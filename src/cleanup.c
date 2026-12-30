/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaog <joaog@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 09:17:28 by joaog             #+#    #+#             */
/*   Updated: 2026/12/30 09:24:08 by joaog            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	cleanup_coders(t_data *data)
{
	int	i;

	if (!data->coders)
		return ;
	i = 0;
	while (i < data->config.number_of_coders)
	{
		pthread_cond_destroy(&data->coders[i].cond);
		i++;
	}
	free(data->coders);
	data->coders = NULL;
}

static void	cleanup_dongles(t_data *data)
{
	if (!data->dongles)
		return ;
	free(data->dongles);
	data->dongles = NULL;
}
