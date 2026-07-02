/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/24 16:25:45 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 14:47:08 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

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
