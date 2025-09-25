/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: glancell <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 22:38:01 by glancell          #+#    #+#             */
/*   Updated: 2025/04/23 13:14:01 by glancell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	philosopher(t_philo *philo)
{
	pthread_t	death_thread;

	sem_wait(philo->data->meal_lock);
	philo->last_meal_time = get_time();
	sem_post(philo->data->meal_lock);
	pthread_create(&death_thread, NULL, monitor_death, philo);
	pthread_detach(death_thread);
	if (philo->id % 2 == 0)
		usleep(philo->data->time_to_eat * 1000 / 2);
	while (1)
	{
		eat(philo);
		if (philo->data->must_eat != -1
			&& philo->meals_eaten >= philo->data->must_eat)
		{
			sem_post(philo->data->meals);
			exit(0);
		}
		sleep_philo(philo);
		think(philo);
	}
}

void	eat(t_philo *philo)
{
	sem_wait(philo->data->forks);
	print_status(philo, "has taken a fork");
	sem_wait(philo->data->forks);
	print_status(philo, "has taken a fork");
	print_status(philo, "is eating");
	sem_wait(philo->data->meal_lock);
	philo->last_meal_time = get_time();
	sem_post(philo->data->meal_lock);
	usleep(philo->data->time_to_eat * 1000);
	philo->meals_eaten++;
	sem_post(philo->data->forks);
	sem_post(philo->data->forks);
}

void	think(t_philo *philo)
{
	print_status(philo, "is thinking");
	usleep(100);
}

void	sleep_philo(t_philo *philo)
{
	print_status(philo, "is sleeping");
	usleep(philo->data->time_to_sleep * 1000);
}
