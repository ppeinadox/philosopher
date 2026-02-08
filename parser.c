/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ppeinado <ppeinado@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 17:15:00 by ppeinado          #+#    #+#             */
/*   Updated: 2026/02/06 17:15:00 by ppeinado         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ft_parse_args(t_data *data, char **argv, int argc)
{
	data->n_philos = ft_atou(argv[1]);
	if (data->n_philos < 1)
		return (0);
	data->time_to_die = ft_atou(argv[2]);
	if (data->time_to_die < 0)
		return (0);
	data->time_to_eat = ft_atou(argv[3]);
	if (data->time_to_eat < 0)
		return (0);
	data->time_to_sleep = ft_atou(argv[4]);
	if (data->time_to_sleep < 0)
		return (0);
	data->n_times_eat = 0;
	if (argc == 6)
	{
		data->n_times_eat = ft_atou(argv[5]);
		if (data->n_times_eat < 0)
			return (0);
	}
	return (1);
}

t_data	*ft_init_philo(char **argv, int argc)
{
	t_data	*data;

	data = malloc(sizeof(t_data));
	if (!data)
		return (NULL);
	if (!ft_parse_args(data, argv, argc))
		return (free(data), NULL);
	data->forks = ft_create_forks(data->n_philos);
	if (!data->forks)
		return (free(data), NULL);
	pthread_mutex_init(&data->print_mutex, NULL);
	pthread_mutex_init(&data->dead_mutex, NULL);
	data->dead_flag = 0;
	data->start_time = 0;
	return (data);
}

t_philo	*ft_create_philos(t_data *data)
{
	t_philo	*philos;
	int		n;

	philos = malloc(sizeof(t_philo) * data->n_philos);
	if (!philos)
		return (NULL);
	n = 0;
	while (n < data->n_philos)
	{
		philos[n].id = n;
		philos[n].last_meal = data->start_time;
		philos[n].count_meals = 0;
		philos[n].left_fork = &data->forks[n];
		if (n == (data->n_philos - 1))
			philos[n].right_fork = &data->forks[0];
		else
			philos[n].right_fork = &data->forks[n + 1];
		philos[n].data = data;
		n++;
	}
	return (philos);
}

pthread_mutex_t	*ft_create_forks(int n)
{
	pthread_mutex_t	*forks;
	int				i;
	int				error;

	i = 0;
	forks = malloc(sizeof(pthread_mutex_t) * n);
	if (!forks)
		return (NULL);
	while (n > i)
	{
		error = pthread_mutex_init(&forks[i], NULL);
		if (error != 0)
			return (free(forks), NULL);
		i++;
	}
	return (forks);
}
