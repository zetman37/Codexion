/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   burnout_monitor.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/11 12:00:00 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 18:15:18 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

static int	is_everyone_done(t_context *ctx)
{
	int	i;
	int	done_count;

	i = 0;
	done_count = 0;
	while (i < ctx->num_coders)
	{
		pthread_mutex_lock(&ctx->coders[i].coder_mutex);
		if (ctx->num_compiles != -1
			&& ctx->coders[i].compiles_done >= ctx->num_compiles)
			done_count++;
		pthread_mutex_unlock(&ctx->coders[i].coder_mutex);
		i++;
	}
	if (done_count == ctx->num_coders)
	{
		pthread_mutex_lock(&ctx->sim_mutex);
		ctx->sim_stop = true;
		pthread_mutex_unlock(&ctx->sim_mutex);
		pthread_mutex_lock(&ctx->pool->pool_lock);
		pthread_cond_broadcast(&ctx->pool->pool_cond);
		pthread_mutex_unlock(&ctx->pool->pool_lock);
		return (1);
	}
	return (0);
}

static int	kill_simulation(t_context *ctx, int i)
{
	log_status(&ctx->coders[i], ctx, "burned out");
	pthread_mutex_lock(&ctx->sim_mutex);
	ctx->sim_stop = true;
	pthread_mutex_unlock(&ctx->sim_mutex);
	pthread_mutex_lock(&ctx->pool->pool_lock);
	pthread_cond_broadcast(&ctx->pool->pool_cond);
	pthread_mutex_unlock(&ctx->pool->pool_lock);
	pthread_mutex_unlock(&ctx->coders[i].coder_mutex);
	return (1);
}

void	*burnout_monitor(void *arg)
{
	t_context	*ctx;
	int			i;

	ctx = (t_context *)arg;
	while (!stop_simulation(ctx))
	{
		if (is_everyone_done(ctx))
			return (NULL);
		pthread_mutex_lock(&ctx->pool->pool_lock);
		pthread_cond_broadcast(&ctx->pool->pool_cond);
		pthread_mutex_unlock(&ctx->pool->pool_lock);
		i = 0;
		while (i < ctx->num_coders)
		{
			pthread_mutex_lock(&ctx->coders[i].coder_mutex);
			if (get_current_time_ms() > ctx->coders[i].burnout_deadline)
				return ((void *)(long)kill_simulation(ctx, i));
			pthread_mutex_unlock(&ctx->coders[i].coder_mutex);
			i++;
		}
		usleep(1000);
	}
	return (NULL);
}
