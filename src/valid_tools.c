/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_tools.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: javi <javi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 19:49:43 by javi              #+#    #+#             */
/*   Updated: 2025/10/28 11:25:56 by javi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

static bool ft_number(char *str)
{
	int	i;

	i = -1;
	while (str[i++])
	{
		if (str[i] < '0' || str[i] > '9')
			return (false);
	}
	return (true);
}

bool	checknum(int ac, char **av)
{
	int	i;
	int num;

	i = 0;
	while (++i < ac)
	{
		if (!ft_number(av[i]))
			return (err_msg(ONLY_DIGITS, false, av[i]));
		num = ft_atoi(av[i]);
		if (1 == i && (0 >= num || MAX_PHILOS < num))
			return (err_msg(ERR_PHILONB, false, STR_MAXPHIL));
		if (1 != i && num < 1)
			return (err_msg(ONLY_DIGITS, false, av[i]));
	}
	return (true);
}

void	simulation_delay(time_t begin_time)
{
	while (get_time_ms() < begin_time)
		continue;
}

void	sleep_philo(t_env *env, time_t sleep_tm)
{
	time_t	despierta;

	despierta = get_time_ms() + sleep_tm;
	while (get_time_ms() < despierta)
	{
		if (stopped_sim(env))
			break ;
		usleep(100);
	}
}