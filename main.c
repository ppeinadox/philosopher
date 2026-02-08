/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ppeinado <ppeinado@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 17:15:00 by ppeinado          #+#    #+#             */
/*   Updated: 2026/02/06 17:15:00 by ppeinado         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ft_start_simulation(t_data *data, t_philo *philos)
{
	int			i;
	pthread_t	monitor;

	data->start_time = ft_get_time();
	i = 0;
	while (i < data->n_philos)
	{
		philos[i].last_meal = data->start_time;
		if (pthread_create(&philos[i].thread, NULL,
				ft_philo_routine, &philos[i]) != 0)
			return (0);
		i++;
	}
	if (pthread_create(&monitor, NULL, ft_monitor_routine, philos) != 0)
		return (0);
	i = 0;
	while (i < data->n_philos)
	{
		pthread_join(philos[i].thread, NULL);
		i++;
	}
	pthread_join(monitor, NULL);
	return (1);
}

static void	ft_cleanup(t_data *data, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < data->n_philos)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->dead_mutex);
	free(data->forks);
	free(philos);
	free(data);
}

static int	ft_validate_args(int argc, char **argv)
{
	if (argc < 5 || argc > 6)
	{
		printf("Error: invalid number of arguments\n");
		printf("Usage: ./philo number_of_philosophers time_to_die ");
		printf("time_to_eat time_to_sleep ");
		printf("[number_of_times_each_philosopher_must_eat]\n");
		return (0);
	}
	(void)argv;
	return (1);
}

static int	ft_handle_one_philo(t_data *data)
{
	if (data->n_philos == 1)
	{
		printf("0 1 has taken a fork\n");
		ft_usleep(data->time_to_die);
		printf("%ld 1 died\n", data->time_to_die);
		ft_cleanup(data, NULL);
		return (1);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_data	*data;
	t_philo	*philos;

	if (!ft_validate_args(argc, argv))
		return (1);
	data = ft_init_philo(argv, argc);
	if (!data)
		return (printf("Error: initialization failed\n"), 1);
	if (ft_handle_one_philo(data))
		return (0);
	philos = ft_create_philos(data);
	if (!philos || !ft_start_simulation(data, philos))
		return (printf("Error: simulation failed\n"), 1);
	ft_cleanup(data, philos);
	return (0);
}
