/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaog <joaog@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 20:01:50 by joaog             #+#    #+#             */
/*   Updated: 2026/12/30 09:11:15 by joaog            ###   ########.fr       */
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

static int	init_one_coder(t_coder *coder, int id)
{
	coder->id = id;
	coder->last_compile_start = 0;
	coder->compile_count = 0;
	coder->is_alive = 1;
	coder->has_finished = 0;
	coder->has_grant = 0;
	if (pthread_cond_init(&coder->cond, NULL) != 0)
		return (1);
	return (0);
}

static int	cleanup_coders(t_data *data, int count)
{
	while (count > 0)
	{
		count--;
		pthread_cond_destroy(&data->coders[count].cond);
	}
	free(data->coders);
	data->coders = NULL;
	return (1);
}

int	init_coders(t_data *data)
{
	int	i;

	if (!data || data->config.number_of_coders <= 0)
		return (1);
	data->coders = malloc(sizeof(t_coder)
			* data->config.number_of_coders);
	if (!data->coders)
		return (1);
	i = 0;
	while (i < data->config.number_of_coders)
	{
		if (init_one_coder(&data->coders[i], i))
		{
			cleanup_coders(data, i);
			return (1);
		}
		i++;
	}
	return (0);
}

int	init_dongles(t_data *data)
{
	int	i;

	data->dongles = malloc(sizeof(t_dongle)
			* data->config.number_of_coders);
	if (!data->dongles)
		return (1);
	i = 0;
	while (i < data->config.number_of_coders)
	{
		data->dongles[i].id = i;
		data->dongles[i].is_available = 1;
		data->dongles[i].available_at = 0;
		i++;
	}
	return (0);
}
