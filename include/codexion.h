/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 20:59:34 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 17:44:27 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/time.h>
# include "../src/scheduler/scheduler.h"
# include "../src/dongle/dongle.h"

typedef struct s_dongle			t_dongle;
typedef struct s_dongle_pool	t_dongle_pool;

typedef enum e_sched_policy
{
	CX_SCHED_FIFO,
	CX_SCHED_EDF
}	t_sched_policy;

typedef struct s_context
{
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	sim_mutex;
	pthread_cond_t	sim_cond;
	int				num_coders;
	int				burnout_time;
	int				compile_time;
	int				debug_time;
	int				refactor_time;
	int				dongle_cooldown;
	int				num_compiles;
	long			start_time;
	bool			sim_stop;
	int				burned_out_id;
	t_sched_policy	policy;
	struct s_coder	*coders;
	t_dongle_pool	*pool;
}	t_context;

typedef struct s_coder
{
	int				id;
	pthread_t		thread;
	pthread_mutex_t	coder_mutex;
	int				compiles_done;
	bool			is_done;
	long			last_compile_start;
	long			burnout_deadline;
	long			request_time;
	bool			is_waiting;
	int				required_compiles;
	int				left_dongle;
	int				right_dongle;
	int				prev_id;
	int				next_id;
	t_context		*context;
}	t_coder;

long	get_current_time_ms(void);
int		stop_simulation(t_context *ctx);
void	log_status(t_coder *coder, t_context *ctx, const char *msg);
void	do_pause(t_context *ctx, long ms);
void	*coder_lifecircle(void *arg);
void	*burnout_monitor(void *arg);
int		parse_args(int argc, char **argv, t_context *ctx);
int		fifo_priority(t_coder *c, t_coder *other);
int		edf_priority(t_coder *c, t_coder *other);

#endif
