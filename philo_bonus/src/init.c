/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: glancell <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/18 15:25:00 by glancell          #+#    #+#             */
/*   Updated: 2025/04/23 13:12:54 by glancell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

int	init_data(t_data *data, int argc, char **argv)
{
	data->num_philos = ft_atoi(argv[1]);
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	data->must_eat = -1;
	if (argc == 6)
		data->must_eat = ft_atoi(argv[5]);
	if (data->num_philos <= 0 || data->time_to_die <= 0
		|| data->time_to_eat <= 0 || data->time_to_sleep <= 0
		|| (argc == 6 && data->must_eat <= 0))
	{
		printf("Invalid arguments\n");
		return (1);
	}
	data->philos = malloc(sizeof(t_philo) * data->num_philos);
	if (!data->philos)
		return (1);
	return (0);
}

int	init_semaphores(t_data *data)
{
	sem_unlink(SEM_FORKS);
	sem_unlink(SEM_PRINT);
	sem_unlink(SEM_DEATH);
	sem_unlink(SEM_MEALS);
	sem_unlink(SEM_MEAL_LOCK);
	data->forks = sem_open(SEM_FORKS, O_CREAT, 0644, data->num_philos);
	data->print = sem_open(SEM_PRINT, O_CREAT, 0644, 1);
	data->death = sem_open(SEM_DEATH, O_CREAT, 0644, 0);
	data->meals = sem_open(SEM_MEALS, O_CREAT, 0644, 0);
	data->meal_lock = sem_open(SEM_MEAL_LOCK, O_CREAT, 0644, 1);
	if (data->forks == SEM_FAILED || data->print == SEM_FAILED
		|| data->death == SEM_FAILED || data->meals == SEM_FAILED
		|| data->meal_lock == SEM_FAILED)
	{
		printf("Semaphore creation failed\n");
		return (1);
	}
	return (0);
}

void	init_philos(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_meal_time = 0;
		data->philos[i].data = data;
		i++;
	}
}
