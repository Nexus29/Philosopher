/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: glancell <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/06 14:36:21 by glancell          #+#    #+#             */
/*   Updated: 2025/04/23 13:10:34 by glancell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>
# include <semaphore.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <pthread.h>
# include <signal.h>

# define SEM_FORKS "/forks"
# define SEM_PRINT "/print"
# define SEM_DEATH "/death"
# define SEM_MEALS "/meals"
# define SEM_MEAL_LOCK "/meal_lock"

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal_time;
	pid_t			pid;
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	int		num_philos;
	int		time_to_die;
	int		time_to_eat;
	int		time_to_sleep;
	int		must_eat;
	long	start_time;
	sem_t	*forks;
	sem_t	*print;
	sem_t	*death;
	sem_t	*meals;
	sem_t	*meal_lock;
	t_philo	*philos;
}	t_data;

// Init functions
int		init_data(t_data *data, int argc, char **argv);
int		init_semaphores(t_data *data);
void	init_philos(t_data *data);

// Philosopher functions
void	philosopher(t_philo *philo);
void	eat(t_philo *philo);
void	think(t_philo *philo);
void	sleep_philo(t_philo *philo);

// Monitor functions
void	*monitor_death(void *arg);
void	*monitor_meals(void *arg);

// Utils functions
long	get_time(void);
void	print_status(t_philo *philo, char *status);
void	clean_exit(t_data *data);
int		ft_atoi(const char *str);

#endif
