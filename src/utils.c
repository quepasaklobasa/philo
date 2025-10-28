/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: javi <javi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 10:55:49 by javi              #+#    #+#             */
/*   Updated: 2025/10/28 11:38:14 by javi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

unsigned long int ft_atoi(const char *str)
{
	unsigned long int	res;
	int					i;
	unsigned long int	sign;
	
	res = 0;
	i = 0;
	sign = 1;
	while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
		i++;
	if(str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++; 
	}
	while (str[i] >= 48 && str[i] <= 57)
	{
		res = res * 10 + (str[i] - 48);
		i++;
	}
	return (res * sign);
}

void	destroy_mtx(t_env *env)
{
	unsigned int	i;
	
	i = -1;
	while (++i < env->count)
	{
		pthread_mutex_destroy(&env->fork_mtx[i]);
		pthread_mutex_destroy(&env->arr_philo[i]->meal_mtx);
	}
	pthread_mutex_destroy(&env->write_mtx);
	pthread_mutex_destroy(&env->sim_mtx);
}

void	*free_env(t_env *env)
{
	unsigned int	i;
	
	if (!env)
		return (NULL);
	if (env->fork_mtx != NULL)
		free(env->fork_mtx);
	if (env->arr_philo != NULL)
	{
		i = 0;
		while (i < env->count)
		{
			if (env->arr_philo[i] != NULL)
				free(env->arr_philo[i]);
			i++;
		}
		free(env->arr_philo);
	}
	free(env);
	return (NULL);
}
	
int err_msg(char *msg, int exit, char *param)
{
	if (!param)
		printf(msg, PHILOSTR);
	else
		printf(msg, PHILOSTR, param);
	return (exit);
}

time_t	get_time_ms(void)
{
	struct	timeval	time;
	
	gettimeofday(&time, NULL);
	return ((time.tv_usec / 1000) + (time.tv_sec * 1000));
}
