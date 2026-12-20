/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaog <joaog@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 12:17:48 by joaog             #+#    #+#             */
/*   Updated: 2026/12/20 13:35:16 by joaog            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	request_has_higher_priority(t_request a, t_request b)
{
	if (a.key < b.key)
		return (1);
	if (a.key == b.key && a.seq < b.seq)
		return (1);
	return (0);
}

void	swap_requests(t_request *a, t_request *b)
{
	t_request	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	sift_up(t_heap *heap, int i)
{
	int			parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (request_has_higher_priority(
				heap->data[i], heap->data[parent]))
		{
			swap_requests(&heap->data[i], &heap->data[parent]);
			i = parent;
		}
		else
			break ;
	}
}

void	sift_down(t_heap *heap, int i)
{
	int			left;
	int			right;
	int			smallest;

	while (1)
	{
		left = (2 * i) + 1;
		right = (2 * i) + 2;
		smallest = i;
		if (left < heap->size
			&& request_has_higher_priority(
				heap->data[left], heap->data[smallest]))
			smallest = left;
		if (right < heap->size
			&& request_has_higher_priority(
				heap->data[right], heap->data[smallest]))
			smallest = right;
		if (smallest == i)
			break ;
		swap_requests(&heap->data[i], &heap->data[smallest]);
		i = smallest;
	}
}
