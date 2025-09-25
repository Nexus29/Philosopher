/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: glancell <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/06 14:36:21 by glancell          #+#    #+#             */
/*   Updated: 2025/04/22 13:50:40 by glancell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <sys/time.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_philo
{
	int				id;
	int				eat_count;
	long			last_meal;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	int				num_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat;
	int				stop;
	long			start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print;
	pthread_mutex_t	death;
	pthread_mutex_t	meal_update;
	t_philo			*philos;
}	t_data;

// Function prototypes
int		init_data(t_data *data, int argc, char **argv);
int		init_philos(t_data *data);
int		init_forks(t_data *data);

// Simulation
void	start_simulation(t_data *data);
void	*philo_routine(void *arg);
void	monitor_philos(t_data *data);

// Utility
int		ft_atoi(char *nbr);
void	cleanup(t_data *data);
long	get_time(void);
void	print_status(t_philo *philo, char *status);
void	smart_sleep(long time);
void	update_last_meal(t_philo *philo);
long	read_last_meal(t_philo *philo);

#endif