/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/24 16:26:05 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 14:55:05 by asylla           ###   ########.fr       */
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

void	do_pause(t_context *ctx, long ms)
{
	long	start;

	start = get_current_time_ms();
	while (!stop_simulation(ctx))
	{
		if (get_current_time_ms() - start >= ms)
			break ;
		usleep(500);
	}
}

long	timestamp_now(t_context *ctx)
{
	return (get_current_time_ms() - ctx->start_time);
}
