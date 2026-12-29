/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaog <joaog@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 20:01:50 by joaog             #+#    #+#             */
/*   Updated: 2026/12/29 20:13:33 by joaog            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_data(t_data *data, t_config *config)
{
	if (!data || !config)
		return (1);
	data->config = *config;
	data->coders = NULL;
	data->dongles = NULL;
	data->heap.data = NULL;
	data->heap.size = 0;
	data->heap.capacity = 0;
	data->start_time = 0;
	data->request_seq = 0;
	data->stop = 0;
	if (pthread_mutex_init(&data->mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->print_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&data->mutex);
		return (1);
	}
	return (0);
}
