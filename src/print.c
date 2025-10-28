/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: javi <javi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 09:09:58 by javi              #+#    #+#             */
/*   Updated: 2025/10/28 12:25:43 by javi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

static void	status_print(t_philo *arr_philo, char *s)
{
	printf("%ld %d %s\n", get_time_ms() - arr_philo->env->start_tm,
		arr_philo->seat + 1, s);
}

void	status_write(t_philo *arr_philo, bool flag, t_status action)
{
	pthread_mutex_lock(&arr_philo->env->write_mtx);
	if (true == stopped_sim(arr_philo->env) && false == flag)
	{
		pthread_mutex_unlock(&arr_philo->env->write_mtx);
		return ;
	}
	if (action == DEAD)
		status_print(arr_philo, "died");
	else if (action == FEASTING)
		status_print(arr_philo, "is feasting");
	else if (action == DREAMING)
		status_print(arr_philo, "is dreaming");
	else if (action == PONDERING)
		status_print(arr_philo, "is pondering");
	else if (action == GET_F1 || action == GET_F2)
		status_print(arr_philo, "has taken a fork");	
	pthread_mutex_unlock(&arr_philo->env->write_mtx);
}

void	print_output(t_env *env)
{
	unsigned int	i;
	unsigned int	count;
	
	count = 0;
	i = -1;
	while (++i < env->count)
	{
		if (env->arr_philo[i]->meals_eaten >= (unsigned int)env->meal_limit)
			count++;
	}
	pthread_mutex_lock(&env->write_mtx);
	printf("%u/%u philosophers had minimum of %d meals \n", count, 
			env->count, env->meal_limit);
	pthread_mutex_unlock(&env->write_mtx);
	return ;
}
