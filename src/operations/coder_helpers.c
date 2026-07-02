/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_helpers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/24 16:27:01 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 17:00:19 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

static void	perform_compile(t_coder *c, t_context *ctx)
{
	acquire_dongle_pair(c, ctx, ctx->pool);
	if (stop_simulation(ctx))
		return ;
	pthread_mutex_lock(&c->coder_mutex);
	c->last_compile_start = get_current_time_ms();
	c->burnout_deadline = c->last_compile_start + ctx->burnout_time;
	c->compiles_done++;
	pthread_mutex_unlock(&c->coder_mutex);
	do_pause(ctx, ctx->compile_time);
	release_dongle_pair(c, ctx, ctx->pool);
}

static int	should_stop(t_coder *c, t_context *ctx)
{
	if (stop_simulation(ctx))
		return (1);
	if (ctx->num_compiles != -1 && c->compiles_done >= ctx->num_compiles)
		return (1);
	return (0);
}

void	*coder_lifecircle(void *arg)
{
	t_coder		*c;
	t_context	*ctx;

	c = (t_coder *)arg;
	ctx = c->context;
	if (c->id % 2 == 0)
		do_pause(ctx, 1);
	while (!should_stop(c, ctx))
	{
		perform_compile(c, ctx);
		if (should_stop(c, ctx))
			break ;
		log_status(c, ctx, "is debugging");
		do_pause(ctx, ctx->debug_time);
		log_status(c, ctx, "is refactoring");
		do_pause(ctx, ctx->refactor_time);
	}
	return (NULL);
}
