/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: javi <javi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 21:39:34 by jcouto            #+#    #+#             */
/*   Updated: 2025/10/28 12:24:20 by javi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <time.h>
# include <pthread.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdbool.h>
# include <sys/time.h>
# include <limits.h>

# define MAX_PHILOS 200
# define STR_MAXPHIL "200"
# define PHILOSTR "Philo"
# define PHILOSTRBONUS "Philo bonus"

# define ERR_ARGS "\e[31m%s expects 4 or 5 arguments.\n\e[0m"
# define ONLY_DIGITS "\e[32m%s takes only numbers between 1 and INT_MAX.\n\e[0m"
# define ERR_PHILONB "\e[35m%s needs between 1 and %s thinkers.\n\e[0m"
# define INVAL_PARAM "\e[36m%s: Invalid parameters\n\e[0m. "

typedef enum e_status
{
	DEAD,
	FEASTING,
	DREAMING,
	PONDERING,
	GET_F1,
	GET_F2
}					t_status;

typedef struct	s_philo {
	pthread_t		th_id;
	int				seat;
	int				lfork;
	int				rfork;
	time_t	last_meal_ts;
	unsigned int	meals_eaten;
	pthread_mutex_t	meal_mtx;
	struct s_env	*env;
}	t_philo;

typedef struct	s_env { 
	unsigned int	count;
	time_t			time_to_die;
	time_t			time_to_eat;
	time_t			time_to_sleep;
	bool			stop_sim;
	int				meal_limit;
	time_t			start_tm;
	pthread_mutex_t	*fork_mtx;
	pthread_mutex_t	write_mtx;
	pthread_mutex_t	sim_mtx;
	pthread_t		shinigami;
	t_philo			**arr_philo;
}	t_env;

//Function prototypes
time_t				get_time_ms(void);
int					init_env(int ac, char **av, t_env *env);
int					init_mutexes(t_env *env);
void				cleanup_resources(t_env *env);
void				sleep_philo(t_env *env, time_t sleep_tm);
void				*philosophing(void *env);
void				simulation_delay(time_t begin_time);
unsigned long int	ft_atoi(const char *str);
bool				checknum(int ac, char **av);
int					err_msg(char *msg, int exit, char *param);
t_philo 			**init_philos(t_env *env);
void				print_output(t_env *env);
void				status_write(t_philo *arr_philo, bool shinigami_eye, t_status action);
void				*free_env(t_env *env);
void				destroy_mtx(t_env *env);
void				*shinigami_eyes(void *env_data);
bool				stopped_sim(t_env *env);

#endif