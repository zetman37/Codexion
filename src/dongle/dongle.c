/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 13:25:43 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 17:37:52 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dongle.h"
#include <stdlib.h>

void	pool_init(t_dongle_pool *pool, int num_dongle)
{
	int	i;

	pool->array = malloc(sizeof(t_dongle) * num_dongle);
	if (!pool->array)
		return ;
	pool->total_count = num_dongle;
	pthread_mutex_init(&pool->pool_lock, NULL);
	pthread_cond_init(&pool->pool_cond, NULL);
	i = 0;
	while (i < num_dongle)
	{
		pool->array[i].dongle_id = i;
		pool->array[i].is_busy = false;
		pool->array[i].ready_at = 0;
		pthread_mutex_init(&pool->array[i].lock, NULL);
		pthread_cond_init(&pool->array[i].cond, NULL);
		i++;
	}
}

void	pool_destroy(t_dongle_pool *pool)
{
	int	i;

	i = 0;
	while (i < pool->total_count)
	{
		pthread_mutex_destroy(&pool->array[i].lock);
		pthread_cond_destroy(&pool->array[i].cond);
		i++;
	}
	pthread_mutex_destroy(&pool->pool_lock);
	pthread_cond_destroy(&pool->pool_cond);
	free(pool->array);
}
