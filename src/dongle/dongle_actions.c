/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_actions.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/24 16:25:13 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 18:03:46 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"
#include "dongle.h"

static int	check_priority(t_coder *c, t_coder *other, t_context *ctx)
{
	if (!other->is_waiting)
		return (1);
	if (ctx->policy == CX_SCHED_FIFO)
		return (fifo_priority(c, other));
	if (ctx->policy == CX_SCHED_EDF)
		return (edf_priority(c, other));
	return (1);
}

static int	can_take(t_coder *c, t_context *ctx, t_dongle_pool *p)
{
	long		now;
	t_dongle	*l;
	t_dongle	*r;

	if (c->left_dongle == c->right_dongle)
		return (0);
	now = get_current_time_ms();
	l = &p->array[c->left_dongle];
	r = &p->array[c->right_dongle];
	if (l->is_busy || r->is_busy || now < l->ready_at || now < r->ready_at)
		return (0);
	if (!check_priority(c, &ctx->coders[c->prev_id], ctx))
		return (0);
	if (!check_priority(c, &ctx->coders[c->next_id], ctx))
		return (0);
	return (1);
}

void	acquire_dongle_pair(t_coder *c, t_context *ctx, t_dongle_pool *p)
{
	pthread_mutex_lock(&p->pool_lock);
	c->is_waiting = true;
	c->request_time = get_current_time_ms();
	while (1)
	{
		if (stop_simulation(ctx))
		{
			pthread_mutex_unlock(&p->pool_lock);
			return ;
		}
		if (can_take(c, ctx, p))
		{
			p->array[c->left_dongle].is_busy = true;
			p->array[c->right_dongle].is_busy = true;
			c->is_waiting = false;
			pthread_mutex_unlock(&p->pool_lock);
			log_status(c, ctx, "has taken a dongle");
			log_status(c, ctx, "has taken a dongle");
			log_status(c, ctx, "is compiling");
			return ;
		}
		pthread_cond_wait(&p->pool_cond, &p->pool_lock);
	}
}

void	release_dongle_pair(t_coder *c, t_context *ctx, t_dongle_pool *p)
{
	long	now;

	pthread_mutex_lock(&p->pool_lock);
	now = get_current_time_ms();
	p->array[c->left_dongle].is_busy = false;
	p->array[c->left_dongle].ready_at = now + ctx->dongle_cooldown;
	p->array[c->right_dongle].is_busy = false;
	p->array[c->right_dongle].ready_at = now + ctx->dongle_cooldown;
	pthread_cond_broadcast(&p->pool_cond);
	pthread_mutex_unlock(&p->pool_lock);
}
