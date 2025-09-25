/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: glancell <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/06 14:34:23 by glancell          #+#    #+#             */
/*   Updated: 2025/04/22 14:15:54 by glancell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_status(t_philo *philo, char *status)
{
	pthread_mutex_lock(&philo->data->death);
	if (!philo->data->stop)
	{
		pthread_mutex_lock(&philo->data->print);
		printf("%ld %d %s\n", get_time() - philo->data->start_time,
			philo->id, status);
		pthread_mutex_unlock(&philo->data->print);
	}
	pthread_mutex_unlock(&philo->data->death);
}

int	ft_atoi(char *nbr)
{
	int	i;
	int	atoi;
	int	min;

	i = 0;
	atoi = 0;
	min = 1;
	while ((nbr[i] >= 9 && nbr[i] <= 13) || nbr[i] == 32)
		i++;
	if (nbr[i] == '+' || nbr[i] == '-')
	{
		if (nbr[i] == '-')
		{
			min = -min;
		}
		i++;
	}
	while (nbr[i] >= '0' && nbr[i] <= '9')
	{
		atoi = ((atoi * 10) + (nbr[i] - 48));
		i++;
	}
	return (atoi * min);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc < 5 || argc > 6)
	{
		printf("Usage: %s nbr_philosophers death eat sleep cycle\n", argv[0]);
		return (1);
	}
	if (init_data(&data, argc, argv))
		return (1);
	if (init_forks(&data))
	{
		pthread_mutex_destroy(&data.print);
		pthread_mutex_destroy(&data.death);
		pthread_mutex_destroy(&data.meal_update);
		return (1);
	}
	if (init_philos(&data))
		return (cleanup(&data), 1);
	start_simulation(&data);
	monitor_philos(&data);
	cleanup(&data);
	return (0);
}
