/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ppeinado <ppeinado@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 17:15:00 by ppeinado          #+#    #+#             */
/*   Updated: 2026/02/06 17:15:00 by ppeinado         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ft_check_philo_death(t_philo *philo)
{
	long	time_since_meal;
	long	timestamp;

	pthread_mutex_lock(&philo->data->dead_mutex);
	time_since_meal = ft_get_time() - philo->last_meal;
	if (time_since_meal > philo->data->time_to_die)
	{
		pthread_mutex_unlock(&philo->data->dead_mutex);
		pthread_mutex_lock(&philo->data->print_mutex);
		pthread_mutex_lock(&philo->data->dead_mutex);
		philo->data->dead_flag = 1;
		timestamp = ft_get_time() - philo->data->start_time;
		printf("%ld %d died\n", timestamp, philo->id + 1);
		pthread_mutex_unlock(&philo->data->dead_mutex);
		pthread_mutex_unlock(&philo->data->print_mutex);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->dead_mutex);
	return (0);
}

static int	ft_check_all_ate(t_data *data, t_philo *philos)
{
	int	i;
	int	all_ate;

	if (data->n_times_eat <= 0)
		return (0);
	i = 0;
	all_ate = 1;
	pthread_mutex_lock(&data->dead_mutex);
	while (i < data->n_philos)
	{
		if (philos[i].count_meals < data->n_times_eat)
		{
			all_ate = 0;
			break ;
		}
		i++;
	}
	pthread_mutex_unlock(&data->dead_mutex);
	if (all_ate)
		ft_set_dead(data);
	return (all_ate);
}

void	*ft_monitor_routine(void *arg)
{
	t_philo	*philos;
	int		i;

	philos = (t_philo *)arg;
	while (!ft_check_dead(philos[0].data))
	{
		i = 0;
		while (i < philos[0].data->n_philos)
		{
			if (ft_check_philo_death(&philos[i]))
				return (NULL);
			i++;
		}
		if (ft_check_all_ate(philos[0].data, philos))
			return (NULL);
		usleep(500);
	}
	return (NULL);
}
