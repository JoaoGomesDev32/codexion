/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaog <joaog@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 12:25:56 by joaog             #+#    #+#             */
/*   Updated: 2026/12/20 13:27:08 by joaog            ###   ########.fr       */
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

int	heap_push(t_heap *heap, t_request request)
{
	if (!heap || !heap->data || heap->size >= heap->capacity)
		return (1);
	heap->data[heap->size] = request;
	heap->size++;
	sift_up(heap, heap->size - 1);
	return (0);
}

int	heap_pop(t_heap *heap, t_request *request)
{
	if (!heap || !heap->data || !request || heap->size <= 0)
		return (1);
	*request = heap->data[0];
	heap->data[0] = heap->data[heap->size - 1];
	heap->size--;
	if (heap->size > 0)
		sift_down(heap, 0);
	return (0);
}
