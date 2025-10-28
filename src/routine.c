/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: javi <javi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 15:53:56 by javi              #+#    #+#             */
/*   Updated: 2025/10/28 12:21:39 by javi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

static void eating_sleeping(t_philo *arr_philo)
{
	pthread_mutex_lock(&arr_philo->env->fork_mtx[arr_philo->lfork]);
	status_write(arr_philo, false, GET_F1);
	pthread_mutex_lock(&arr_philo->env->fork_mtx[arr_philo->rfork]);
	status_write(arr_philo, false, GET_F2);
	status_write(arr_philo, false, FEASTING);
	pthread_mutex_lock(&arr_philo->meal_mtx);
	arr_philo->last_meal_ts = get_time_ms();
	pthread_mutex_unlock(&arr_philo->meal_mtx);
	sleep_philo(arr_philo->env, arr_philo->env->time_to_eat);
}

static void thinking(t_philo *arr_philo, bool flag)
{
	time_t	think_time;

	think_time = 0;

	pthread_mutex_lock(&arr_philo->meal_mtx);
	think_time = (arr_philo->env->time_to_die
				- (get_time_ms() - arr_philo->last_meal_ts)
				- arr_philo->env->time_to_eat) / 2;
	pthread_mutex_unlock(&arr_philo->meal_mtx);
	if (0 > think_time)
		think_time = 0;
	if (0 == think_time && flag == true)
		think_time = 1;
	if (600 < think_time)
		think_time = 200;
	if (flag == false)
		status_write(arr_philo, false, PONDERING);
	sleep_philo(arr_philo->env, think_time);
}

void	*single_execute(t_philo *arr_philo)
{
	pthread_mutex_lock(&arr_philo->env->fork_mtx[arr_philo->lfork]);
	status_write(arr_philo, false, GET_F1);
	sleep_philo(arr_philo->env, arr_philo->env->time_to_die);
	status_write(arr_philo, false, DEAD);
	pthread_mutex_unlock(&arr_philo->env->fork_mtx[arr_philo->lfork]);
	return (NULL);
}

void    *philosophing(void *env)
{
	t_philo *arr_philo;
	
	arr_philo = (t_philo *)env;
	if (0 == arr_philo->env->meal_limit)
		return (NULL);
	pthread_mutex_lock(&arr_philo->meal_mtx);
	arr_philo->last_meal_ts = arr_philo->env->start_tm;
	pthread_mutex_unlock(&arr_philo->meal_mtx);
	simulation_delay(arr_philo->env->start_tm);
	if (arr_philo->env->time_to_die == 0)
		return (NULL);
	if (arr_philo->env->count == 1)
		return (single_execute(arr_philo));
	else if (arr_philo->seat % 2)
		thinking(arr_philo, true);
	while (stopped_sim(arr_philo->env) == false)
	{
		eating_sleeping(arr_philo);
		thinking(arr_philo, false);
	}
	return (NULL);
}
