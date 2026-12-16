/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaog <joaog@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:31:26 by joaog             #+#    #+#             */
/*   Updated: 2026/12/16 14:03:34 by joaog            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	str_to_long(const char *s, long *out)
{
	long	n;
	int		i;

	if (!s || !s[0])
		return (1);
	n = 0;
	i = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (1);
		n = n * 10 + (s[i] - '0');
		if (n > INT_MAX)
			return (1);
		i++;
	}
	*out = n;
	return (0);
}

static int	parse_scheduler(const char *s, t_scheduler *out)
{
	if (strcmp(s, "fifo") == 0)
	{
		*out = POLICY_FIFO;
		return (0);
	}
	else if (strcmp(s, "edf") == 0)
	{
		*out = POLICY_EDF;
		return (0);
	}
	return (1);
}

static int	parse_numbers(char **argv, t_config *config)
{
	long	tmp;

	if (str_to_long(argv[1], &tmp) || tmp < 1)
		return (1);
	config->number_of_coders = (int)tmp;
	if (str_to_long(argv[2], &tmp) || tmp < 1)
		return (1);
	config->time_to_burnout = tmp;
	if (str_to_long(argv[3], &tmp) || tmp < 1)
		return (1);
	config->time_to_compile = tmp;
	if (str_to_long(argv[4], &tmp) || tmp < 1)
		return (1);
	config->time_to_debug = tmp;
	return (0);
}

static int	parse_rest(char **argv, t_config *config)
{
	long	tmp;

	if (str_to_long(argv[5], &tmp) || tmp < 1)
		return (1);
	config->time_to_refactor = tmp;
	if (str_to_long(argv[6], &tmp) || tmp < 1)
		return (1);
	config->number_of_compiles_required = (int)tmp;
	if (str_to_long(argv[7], &tmp))
		return (1);
	config->dongle_cooldown = tmp;
	if (parse_scheduler(argv[8], &config->scheduler))
		return (1);
	return (0);
}

int	parse_args(int argc, char **argv, t_config *config)
{
	if (argc != 9)
	{
		fprintf(stderr, "Error: expected 8 arguments\n");
		return (1);
	}
	if (parse_numbers(argv, config))
	{
		fprintf(stderr, "Error: invalid number\n");
		return (1);
	}
	if (parse_rest(argv, config))
	{
		fprintf(stderr, "Error: value is wrong\n");
		return (1);
	}
	return (0);
}
