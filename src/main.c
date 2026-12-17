/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaog <joaog@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:23:34 by joaog             #+#    #+#             */
/*   Updated: 2026/12/17 12:33:05 by joaog            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* int	main(int argc, char **argv)
{
	t_config	config;

	if (parse_args(argc, argv, &config))
		return (1);
	printf("coders=%d burnout=%ld compile=%ld debug=%ld refactor=%ld\n",
		config.number_of_coders, config.time_to_burnout,
		config.time_to_compile, config.time_to_debug,
		config.time_to_refactor);
	printf("compiles=%d cooldown=%ld scheduler=%d\n",
		config.number_of_compiles_required, config.dongle_cooldown,
		config.scheduler);
	return (0);
} */

int main(void)
{
    t_heap heap;

    if (heap_init(&heap, 5) != 0)
        return (1);

    printf("Size: %d\n", heap.size);
    printf("Capacity: %d\n", heap.capacity);

    free(heap.data);
    return (0);
}
