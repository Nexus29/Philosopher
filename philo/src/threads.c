/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: glancell <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/18 15:25:20 by glancell          #+#    #+#             */
/*   Updated: 2025/04/22 17:33:22 by glancell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	start_simulation(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		pthread_create(&data->philos[i].thread, NULL, philo_routine,
			&data->philos[i]);
		i++;
	}
}

static void	support_philo_routine(pthread_mutex_t	*first_fork,
	pthread_mutex_t	*second_fork, t_philo	*philo)
{
	while (1)
	{
		pthread_mutex_lock(first_fork);
		print_status(philo, "has taken a fork");
		pthread_mutex_lock(second_fork);
		print_status(philo, "has taken a fork");
		print_status(philo, "is eating");
		update_last_meal(philo);
		smart_sleep(philo->data->time_to_eat);
		pthread_mutex_lock(&philo->data->meal_update);
		philo->eat_count++;
		pthread_mutex_unlock(&philo->data->meal_update);
		pthread_mutex_unlock(first_fork);
		pthread_mutex_unlock(second_fork);
		print_status(philo, "is sleeping");
		smart_sleep(philo->data->time_to_sleep);
		print_status(philo, "is thinking");
		pthread_mutex_lock(&philo->data->death);
		if (philo->data->stop)
		{
			pthread_mutex_unlock(&philo->data->death);
			break ;
		}
		pthread_mutex_unlock(&philo->data->death);
	}
}

void	*philo_routine(void *arg)
{
	t_philo			*philo;
	pthread_mutex_t	*first_fork;
	pthread_mutex_t	*second_fork;

	philo = (t_philo *)arg;
	first_fork = philo->left_fork;
	second_fork = philo->right_fork;
	if (philo->data->num_philos == 1)
	{
		pthread_mutex_lock(first_fork);
		print_status(philo, "has taken a fork");
		smart_sleep(philo->data->time_to_die);
		pthread_mutex_unlock(first_fork);
		return (NULL);
	}
	if (philo->id % 2 == 0)
	{
		first_fork = philo->right_fork;
		second_fork = philo->left_fork;
		usleep(1000);
	}
	support_philo_routine(first_fork, second_fork, philo);
	return (NULL);
}

static void	check_philo_status(t_data *data, int *all_ate)
{
	int		i;
	long	last_meal;

	i = 0;
	*all_ate = 1;
	while (i < data->num_philos)
	{
		last_meal = read_last_meal(&data->philos[i]);
		if (get_time() - last_meal > data->time_to_die)
		{
			print_status(&data->philos[i], "died");
			pthread_mutex_lock(&data->death);
			data->stop = 1;
			pthread_mutex_unlock(&data->death);
			return ;
		}
		pthread_mutex_lock(&data->meal_update);
		if (data->must_eat != -1 && data->philos[i].eat_count < data->must_eat)
			*all_ate = 0;
		pthread_mutex_unlock(&data->meal_update);
		i++;
	}
}

void	monitor_philos(t_data *data)
{
	int	all_ate;

	while (1)
	{
		pthread_mutex_lock(&data->death);
		if (data->stop)
		{
			pthread_mutex_unlock(&data->death);
			break ;
		}
		pthread_mutex_unlock(&data->death);
		check_philo_status(data, &all_ate);
		if (all_ate && data->must_eat != -1)
		{
			pthread_mutex_lock(&data->death);
			data->stop = 1;
			pthread_mutex_unlock(&data->death);
			return ;
		}
		usleep(1000);
	}
}

// philo 199 800 200 200 1