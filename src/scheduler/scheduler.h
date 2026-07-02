/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/11 12:00:00 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 17:41:52 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCHEDULER_H
# define SCHEDULER_H
# define FIFO_SIZE 64
# define EDF_HEAP_SIZE 64

typedef struct s_request
{
	int		id;
	long	arrival_time;
	long	deadline;
}	t_request;

typedef struct s_fifo
{
	t_request	buf[FIFO_SIZE];
	int			head;
	int			tail;
}	t_fifo;

typedef struct s_edf_heap
{
	t_request	heap[EDF_HEAP_SIZE];
	int			count;
}	t_edf_heap;

#endif
