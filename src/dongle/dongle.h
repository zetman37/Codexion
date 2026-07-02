/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 13:25:19 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 17:26:55 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DONGLE_H
# define DONGLE_H

# include <pthread.h>
# include <stdbool.h>

struct	s_coder;
struct	s_context;

typedef struct s_dongle
{
	int				dongle_id;
	bool			is_busy;
	long			ready_at;
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
}					t_dongle;

typedef struct s_dongle_pool
{
	t_dongle		*array;
	int				total_count;
	pthread_mutex_t	pool_lock;
	pthread_cond_t	pool_cond;
}					t_dongle_pool;

void	pool_init(t_dongle_pool *pool, int num_dongle);
void	pool_destroy(t_dongle_pool *pool);
void	acquire_dongle_pair(struct s_coder *c, struct s_context *ctx,
			t_dongle_pool *p);
void	release_dongle_pair(struct s_coder *c, struct s_context *ctx,
			t_dongle_pool *p);

#endif
