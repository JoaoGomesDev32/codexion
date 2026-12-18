/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joagomes <joagomes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 12:25:56 by joaog             #+#    #+#             */
/*   Updated: 2026/12/18 18:41:04 by joagomes         ###   ########.fr       */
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

void	heap_destroy(t_heap *heap)
{
	if (!heap)
		return ;
	free(heap->data);
	heap->data = NULL;
	heap->size = 0;
	heap->capacity = 0;
}

static void	sift_up(t_heap *heap, int i)
{
	int			parent;
	t_request	temp;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (heap->data[i].key < heap->data[parent].key
			|| (heap->data[i].key == heap->data[parent].key
				&& heap->data[i].seq < heap->data[parent].seq))
		{
			temp = heap->data[i];
			heap->data[i] = heap->data[parent];
			heap->data[parent] = temp;
			i = parent;
		}
		else
			break ;
	}
}
