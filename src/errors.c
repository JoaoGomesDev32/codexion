/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaog <joaog@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 14:26:31 by joaog             #+#    #+#             */
/*   Updated: 2026/12/16 14:27:04 by joaog            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static const char	*arg_name(int i)
{
	if (i == 1)
		return ("number_of_coders");
	if (i == 2)
		return ("time_to_burnout");
	if (i == 3)
		return ("time_to_compile");
	if (i == 4)
		return ("time_to_debug");
	if (i == 5)
		return ("time_to_refactor");
	if (i == 6)
		return ("number_of_compiles_required");
	if (i == 7)
		return ("dongle_cooldown");
	return ("scheduler");
}

void	print_usage(int argc)
{
	fprintf(stderr, "Error: expected 8 arguments, got %d\n", argc - 1);
	fprintf(stderr, "Usage: ./codexion number_of_coders time_to_burnout "
		"time_to_compile time_to_debug time_to_refactor "
		"number_of_compiles_required dongle_cooldown scheduler\n");
}

void	print_arg_error(int idx, const char *value)
{
	fprintf(stderr, "Error: invalid %s: '%s'\n", arg_name(idx), value);
	if (idx == 8)
		fprintf(stderr, "       expected 'fifo' or 'edf'\n");
	else if (idx == 7)
		fprintf(stderr, "       expected an integer between 0 and %d\n",
			INT_MAX);
	else
		fprintf(stderr, "       expected an integer between 1 and %d\n",
			INT_MAX);
}
