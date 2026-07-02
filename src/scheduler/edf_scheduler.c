/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edf_scheduler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/11 12:00:00 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 17:42:43 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

int	edf_priority(t_coder *c, t_coder *other)
{
	if (c->burnout_deadline <= other->burnout_deadline)
		return (1);
	return (0);
}

static void	swap_req(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	edf_enqueue(t_edf_heap *h, t_request req)
{
	int	i;
	int	p;

	h->heap[h->count] = req;
	i = h->count;
	h->count++;
	while (i > 0)
	{
		p = (i - 1) / 2;
		if (h->heap[p].deadline <= h->heap[i].deadline)
			break ;
		swap_req(&h->heap[p], &h->heap[i]);
		i = p;
	}
}

t_request	edf_dequeue(t_edf_heap *h)
{
	t_request	res;
	int			i;
	int			child;

	res = h->heap[0];
	h->count--;
	h->heap[0] = h->heap[h->count];
	i = 0;
	while (1)
	{
		child = 2 * i + 1;
		if (child >= h->count)
			break ;
		if (child + 1 < h->count && h->heap[child + 1].deadline
			< h->heap[child].deadline)
			child++;
		if (h->heap[i].deadline <= h->heap[child].deadline)
			break ;
		swap_req(&h->heap[i], &h->heap[child]);
		i = child;
	}
	return (res);
}

int	edf_is_empty(t_edf_heap *h)
{
	return (h->count == 0);
}
