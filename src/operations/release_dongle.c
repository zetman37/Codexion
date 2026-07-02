/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   release_dongle.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/11 12:00:00 by asylla            #+#    #+#             */
/*   Updated: 2026/06/18 17:05:01 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"
#include <sys/time.h>

void	release_dongle(dongle_t *dongle, t_coder *coder, t_context *ctx)
{
	struct timeval	tv;

	(void)coder;
	gettimeofday(&tv, NULL);
	dongle->ready_at = tv.tv_sec * 1000L + tv.tv_usec / 1000L
		+ ctx->dongle_cooldown;
	dongle->is_busy = false;
	pthread_mutex_lock(&dongle->lock);
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->lock);
}
