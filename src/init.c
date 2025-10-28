/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: javi <javi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 10:55:53 by javi              #+#    #+#             */
/*   Updated: 2025/10/27 20:37:39 by javi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

int	init_mutexes(t_env *env)
{
	unsigned int i;
	
	env->fork_mtx = malloc(sizeof(pthread_mutex_t) * env->count);
	if (!env->fork_mtx)
		return (0);
	i = -1;
	while (i++ < env->count)
	{
		if (pthread_mutex_init(&env->fork_mtx[i], 0) != 0)
			return (0); //free as well?
	}
	if (pthread_mutex_init(&env->write_mtx, 0) != 0)
		return (0); //free? env or just the mutex
	if (pthread_mutex_init(&env->sim_mtx, 0) != 0)
		return (0); //same as above
	return (1);
}

t_philo **init_philos(t_env *env)
{
	t_philo			**arr_philo;
	unsigned int	i;

	arr_philo = malloc(sizeof(t_philo) * env->count);
	if (!arr_philo)
		return (0);
	i = -1;
	while (++i < env->count)
	{
		arr_philo[i] = malloc(sizeof(t_philo));
		if (!arr_philo[i] || (pthread_mutex_init(&arr_philo[i]->meal_mtx, 0) != 0))
			return (0);
		arr_philo[i]->env = env;
		arr_philo[i]->seat = i + 1;
		arr_philo[i]->last_meal_ts = 0;
		arr_philo[i]->meals_eaten = 0;
		arr_philo[i]->lfork = arr_philo[i]->seat;
		arr_philo[i]->rfork = (arr_philo[i]->seat + 1) % arr_philo[i]->env->count;
	if (arr_philo[i]->seat % 2)
	{
		arr_philo[i]->lfork = (arr_philo[i]->seat + 1) % arr_philo[i]->env->count;
		arr_philo[i]->rfork = arr_philo[i]->seat;
	}
	}
	return (arr_philo);
}

int init_env(int ac, char **av, t_env *env)
{
	env = malloc(sizeof(t_env) * 1);
	if (!env)
		return (EXIT_FAILURE);
	env->count = ft_atoi(av[1]);
	env->time_to_die = ft_atoi(av[2]);
	env->time_to_eat = ft_atoi(av[3]);
	env->time_to_sleep = ft_atoi(av[4]);
	env->meal_limit = -1;
	env->stop_sim = false;
	if (ac == 6)
		env->meal_limit = ft_atoi(av[5]);
	env->arr_philo = init_philos(env);
	if (!env->arr_philo)
		return (0);
	if (!init_mutexes(env))
		return (0);
	return (1);
}
