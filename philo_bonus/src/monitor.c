/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: glancell <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/18 15:25:20 by glancell          #+#    #+#             */
/*   Updated: 2025/04/23 13:13:22 by glancell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	*monitor_death(void *arg)
{
	t_philo	*philo;
	long	current_time;

	philo = (t_philo *)arg;
	while (1)
	{
		sem_wait(philo->data->meal_lock);
		current_time = get_time();
		if (current_time - philo->last_meal_time > philo->data->time_to_die)
		{
			sem_post(philo->data->meal_lock);
			sem_wait(philo->data->print);
			printf("%ld %d died\n",
				current_time - philo->data->start_time, philo->id);
			sem_post(philo->data->death);
			exit(1);
		}
		sem_post(philo->data->meal_lock);
		usleep(1000);
	}
	return (NULL);
}

void	*monitor_meals(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	i = 0;
	while (i < data->num_philos)
	{
		sem_wait(data->meals);
		i++;
	}
	sem_wait(data->print);
	sem_post(data->death);
	return (NULL);
}
