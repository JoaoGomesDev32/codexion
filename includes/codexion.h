/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaog <joaog@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 11:28:41 by joaog             #+#    #+#             */
/*   Updated: 2026/12/29 19:57:43 by joaog            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <limits.h>
# include <time.h>
# include <pthread.h>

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

typedef struct s_coder
{
	int				id;
	long			last_compile_start;
	int				compile_count;
	int				is_alive;
	int				has_finished;
	int				has_grant;
	pthread_t		thread;
	pthread_cond_t	cond;
}	t_coder;

typedef struct s_dongle
{
	int				id;
	int				is_available;
	long			available_at;
}	t_dongle;

typedef struct s_data
{
	t_config		config;
	t_coder			*coders;
	t_dongle		*dongles;
	t_heap			heap;
	pthread_mutex_t	mutex;
	pthread_mutex_t	print_mutex;
	pthread_t		monitor_thread;
	long			start_time;
	long			request_seq;
	int				stop;
}	t_data;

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
int		init_data(t_data *data, t_config *config);
int		init_coders(t_data *data);
int		init_dongles(t_data *data);
void	destroy_data(t_data *data);

#endif