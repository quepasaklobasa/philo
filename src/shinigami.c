/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shinigami.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: javi <javi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 18:14:30 by javi              #+#    #+#             */
/*   Updated: 2025/10/28 12:09:46 by javi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

void	set_stop_flag(t_env *env, bool flag)
{
	pthread_mutex_lock(&env->sim_mtx);
	env->stop_sim = flag;
	pthread_mutex_unlock(&env->sim_mtx);
}

bool	stopped_sim(t_env *env)
{
	bool	flag;
	
	flag = false;
	pthread_mutex_lock(&env->sim_mtx);
	if (true == env->stop_sim)
		flag = true;
	pthread_mutex_unlock(&env->sim_mtx);
	return (flag);
}

static bool	dead_philosopher(t_philo *arr_philo)
{
	time_t	time;

	time = get_time_ms();
	if ((time - arr_philo->last_meal_ts) >= arr_philo->env->time_to_die)
	{
		set_stop_flag(arr_philo->env, true);
		status_write(arr_philo, true, DEAD);
		pthread_mutex_unlock(&arr_philo->meal_mtx);
		return (true);
	}
	return (false);
}

static bool	set_ending(t_env *env)
{
	bool			sated;
	unsigned int	i;

	sated = true;
	i = -1;
	while (++i < env->count)
	{
		pthread_mutex_lock(&env->arr_philo[i]->meal_mtx);
		if (dead_philosopher(env->arr_philo[i]))
			return (true);
		if (env->meal_limit != -1)
			if (env->arr_philo[i]->meals_eaten < (unsigned int)env->meal_limit)
				sated = false;
		pthread_mutex_unlock(&env->arr_philo[i]->meal_mtx);
	}
	if (sated == true && env->meal_limit != -1)
	{
		set_stop_flag(env, true);
		return (true);
	}
	return (false);
}

void	*shinigami_eyes(void *env_data)
{
	t_env *env;

	env = (t_env *)env_data;
	if (env->meal_limit == 0)
	set_stop_flag(env, false);
	simulation_delay(env->start_tm);
	while (true)
	{
		if (set_ending(env) == true)
			return (NULL);
		usleep(1000);
	}
	return (NULL);
}
