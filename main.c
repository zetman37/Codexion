/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 21:30:15 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 17:34:32 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/codexion.h"

static void	init_coders(t_coder *coders, t_context *ctx)
{
	int	i;

	i = 0;
	while (i < ctx->num_coders)
	{
		coders[i].id = i + 1;
		pthread_mutex_init(&coders[i].coder_mutex, NULL);
		coders[i].compiles_done = 0;
		coders[i].is_done = false;
		coders[i].last_compile_start = get_current_time_ms();
		coders[i].burnout_deadline = coders[i].last_compile_start
			+ ctx->burnout_time;
		coders[i].required_compiles = ctx->num_compiles;
		coders[i].left_dongle = i;
		coders[i].right_dongle = (i + 1) % ctx->num_coders;
		coders[i].prev_id = (i + ctx->num_coders - 1) % ctx->num_coders;
		coders[i].next_id = (i + 1) % ctx->num_coders;
		coders[i].is_waiting = false;
		coders[i].request_time = 0;
		coders[i].context = ctx;
		i++;
	}
}

static void	run_threads(t_coder *coders, int n, t_context *ctx)
{
	int			i;
	pthread_t	monitor;

	i = 0;
	while (i < n)
	{
		pthread_create(&coders[i].thread, NULL, coder_lifecircle, &coders[i]);
		i++;
	}
	pthread_create(&monitor, NULL, burnout_monitor, ctx);
	i = 0;
	while (i < n)
	{
		pthread_join(coders[i].thread, NULL);
		i++;
	}
	pthread_join(monitor, NULL);
}

static void	cleanup(t_coder *coders, t_dongle_pool *pool, t_context *ctx)
{
	int	i;

	if (coders)
	{
		i = 0;
		while (i < ctx->num_coders)
		{
			pthread_mutex_destroy(&coders[i].coder_mutex);
			i++;
		}
		free(coders);
	}
	if (pool && pool->array)
		pool_destroy(pool);
	pthread_mutex_destroy(&ctx->log_mutex);
	pthread_mutex_destroy(&ctx->sim_mutex);
	pthread_cond_destroy(&ctx->sim_cond);
}

int	main(int argc, char **argv)
{
	t_context		ctx;
	t_coder			*coders;
	t_dongle_pool	pool;

	memset(&ctx, 0, sizeof(t_context));
	if (!parse_args(argc, argv, &ctx))
		return (printf("Error: invalid arguments\n"), 1);
	pthread_mutex_init(&ctx.log_mutex, NULL);
	pthread_mutex_init(&ctx.sim_mutex, NULL);
	pthread_cond_init(&ctx.sim_cond, NULL);
	pool.array = NULL;
	pool_init(&pool, ctx.num_coders);
	coders = malloc(sizeof(t_coder) * ctx.num_coders);
	if (!coders || !pool.array)
	{
		cleanup(coders, &pool, &ctx);
		return (1);
	}
	ctx.pool = &pool;
	ctx.coders = coders;
	ctx.start_time = get_current_time_ms();
	init_coders(coders, &ctx);
	run_threads(coders, ctx.num_coders, &ctx);
	cleanup(coders, &pool, &ctx);
	return (0);
}
