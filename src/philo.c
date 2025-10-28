/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: javi <javi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 21:41:32 by jcouto            #+#    #+#             */
/*   Updated: 2025/10/28 11:26:29 by javi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/philo.h"

static int	spawn_threads(t_env *env)
{
	unsigned int	i;

	i = -1;
	env->start_tm = get_time_ms();
	while (++i < env->count)
	{
		if (pthread_create(&env->arr_philo[i]->th_id, NULL,
				&philosophing, env->arr_philo[i]) != 0)
			return (free(env), EXIT_FAILURE);
	}
	if (env->count > 1)
	{
		if (pthread_create(&env->shinigami, NULL, &shinigami_eyes, env) != 0)
			return (free(env), EXIT_FAILURE);
	}
	return (1);
}
static void stop_game(t_env *env)
{
	unsigned int	i;
	
	i = -1;
	while(++i < env->count)
		pthread_join(env->arr_philo[i]->th_id, NULL);
	if (env->count > 1)
		pthread_join(env->shinigami, NULL);
	destroy_mtx(env);
	free_env(env);
}

int main(int ac, char **av)
{
	t_env	env;
	
	if (ac < 5 || ac > 6)
		return (err_msg(ERR_ARGS, EXIT_FAILURE, NULL));
	if (!init_env(ac, av, &env) || !checknum(ac, av))
		return (err_msg(INVAL_PARAM, EXIT_FAILURE, NULL));
	if (spawn_threads(&env)) 
		return (EXIT_FAILURE);
	stop_game(&env);
	printf("well you got to the end of the program\n");
	return (0);
}
