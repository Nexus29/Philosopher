/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: glancell <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/06 14:34:23 by glancell          #+#    #+#             */
/*   Updated: 2025/04/23 13:11:41 by glancell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

int	main(int argc, char **argv)
{
	t_data		data;
	int			i;
	pthread_t	meals_thread;

	if (argc < 5 || argc > 6)
		return (printf("nbr_philo death eat sleep [must_eat]\n"), 1);
	if (init_data(&data, argc, argv))
		return (1);
	if (init_semaphores(&data))
		return (1);
	init_philos(&data);
	data.start_time = get_time();
	if (data.must_eat != -1)
		pthread_create(&meals_thread, NULL, monitor_meals, &data);
	i = 0;
	while (i < data.num_philos)
	{
		data.philos[i].pid = fork();
		if (data.philos[i].pid == 0)
			philosopher(&data.philos[i]);
		i++;
	}
	sem_wait(data.death);
	clean_exit(&data);
	return (0);
}

// 1 800 200 200