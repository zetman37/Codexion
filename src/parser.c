/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asylla <asylla@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 14:37:20 by asylla            #+#    #+#             */
/*   Updated: 2026/06/21 17:19:33 by asylla           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static int	is_valid_int(const char *str)
{
	int	i;

	if (!str || *str == '\0')
		return (0);
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	parse_args(int argc, char **argv, t_context *ctx)
{
	if (argc != 9)
		return (0);
	if (!is_valid_int(argv[1]) || !is_valid_int(argv[2])
		|| !is_valid_int(argv[3]) || !is_valid_int(argv[4])
		|| !is_valid_int(argv[5]) || !is_valid_int(argv[6])
		|| !is_valid_int(argv[7]))
		return (0);
	ctx->num_coders = atoi(argv[1]);
	ctx->burnout_time = atoi(argv[2]);
	ctx->compile_time = atoi(argv[3]);
	ctx->debug_time = atoi(argv[4]);
	ctx->refactor_time = atoi(argv[5]);
	ctx->num_compiles = atoi(argv[6]);
	ctx->dongle_cooldown = atoi(argv[7]);
	if (ctx->num_coders <= 0)
		return (0);
	if (strcmp(argv[8], "fifo") == 0)
		ctx->policy = CX_SCHED_FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		ctx->policy = CX_SCHED_EDF;
	else
		return (0);
	return (1);
}
