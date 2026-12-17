/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaog <joaog@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 12:25:56 by joaog             #+#    #+#             */
/*   Updated: 2026/12/17 12:26:17 by joaog            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	heap_init(t_heap *heap, int capacity)
{
	if (!heap || capacity <= 0)
		return (1);
	heap->data = NULL;
	heap->size = 0;
	heap->capacity = 0;
	heap->data = malloc(sizeof(t_request) * capacity);
	if (!heap->data)
		return (1);
	heap->capacity = capacity;
	return (0);
}
