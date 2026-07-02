/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/24 16:26:40 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 14:43:29 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

long	get_current_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000L) + (tv.tv_usec / 1000L));
}

int	stop_simulation(t_context *ctx)
{
	int	res;

	pthread_mutex_lock(&ctx->sim_mutex);
	res = ctx->sim_stop;
	pthread_mutex_unlock(&ctx->sim_mutex);
	return (res);
}

void	log_status(t_coder *coder, t_context *ctx, const char *msg)
{
	long	time;

	pthread_mutex_lock(&ctx->log_mutex);
	if (!stop_simulation(ctx))
	{
		time = get_current_time_ms() - ctx->start_time;
		printf("%ld %d %s\n", time, coder->id, msg);
	}
	pthread_mutex_unlock(&ctx->log_mutex);
}

long	timestamp_now(t_context *ctx)
{
	return (get_current_time_ms() - ctx->start_time);
}
