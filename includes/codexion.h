/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaog <joaog@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 11:28:41 by joaog             #+#    #+#             */
/*   Updated: 2026/12/28 09:56:19 by joaog            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <limits.h>

typedef enum e_scheduler
{
	POLICY_FIFO,
	POLICY_EDF
}	t_scheduler;

typedef struct s_config
{
	int			number_of_coders;
	long		time_to_burnout;
	long		time_to_compile;
	long		time_to_debug;
	long		time_to_refactor;
	int			number_of_compiles_required;
	long		dongle_cooldown;
	t_scheduler	scheduler;
}	t_config;

typedef struct s_request
{
	int		coder_id;
	long	key;
	long	seq;
}	t_request;

typedef struct s_heap
{
	t_request	*data;
	int			size;
	int			capacity;
}	t_heap;

struct timespec
{
	time_t	tv_sec;
	long	tv_nsec;
};


int		parse_args(int argc, char **argv, t_config *config);
void	print_usage(int argc);
void	print_arg_error(int idx, const char *value);
int		heap_init(t_heap *heap, int capacity);
void	heap_destroy(t_heap *heap);
int		heap_push(t_heap *heap, t_request request);
int		heap_pop(t_heap *heap, t_request *request);
int		request_has_higher_priority(t_request a, t_request b);
void	swap_requests(t_request *a, t_request *b);
void	sift_up(t_heap *heap, int i);
void	sift_down(t_heap *heap, int i);
long	get_time_ms(void);

#endif