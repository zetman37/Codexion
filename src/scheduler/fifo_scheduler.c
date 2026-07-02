/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fifo_scheduler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/11 12:00:00 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 17:42:20 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

int	fifo_priority(t_coder *c, t_coder *other)
{
	if (c->request_time <= other->request_time)
		return (1);
	return (0);
}

void	fifo_enqueue(t_fifo *q, t_request req)
{
	q->buf[q->tail] = req;
	q->tail = (q->tail + 1) % FIFO_SIZE;
}

t_request	fifo_dequeue(t_fifo *q)
{
	t_request	result;

	result = q->buf[q->head];
	q->head = (q->head + 1) % FIFO_SIZE;
	return (result);
}

int	fifo_is_empty(t_fifo *q)
{
	if (q->head == q->tail)
		return (1);
	return (0);
}
