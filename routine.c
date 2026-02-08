/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ppeinado <ppeinado@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 17:15:00 by ppeinado          #+#    #+#             */
/*   Updated: 2026/02/06 17:15:00 by ppeinado         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	ft_take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->left_fork);
		ft_print_status(philo, "has taken a fork");
		pthread_mutex_lock(philo->right_fork);
		ft_print_status(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->right_fork);
		ft_print_status(philo, "has taken a fork");
		pthread_mutex_lock(philo->left_fork);
		ft_print_status(philo, "has taken a fork");
	}
}

static void	ft_eat(t_philo *philo)
{
	ft_take_forks(philo);
	ft_print_status(philo, "is eating");
	pthread_mutex_lock(&philo->data->dead_mutex);
	philo->last_meal = ft_get_time();
	philo->count_meals++;
	pthread_mutex_unlock(&philo->data->dead_mutex);
	ft_usleep(philo->data->time_to_eat);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

static void	ft_sleep(t_philo *philo)
{
	ft_print_status(philo, "is sleeping");
	ft_usleep(philo->data->time_to_sleep);
}

static void	ft_think(t_philo *philo)
{
	long	think_time;

	ft_print_status(philo, "is thinking");
	if (philo->data->n_philos % 2 == 1)
	{
		think_time = (philo->data->time_to_eat * 2
				- philo->data->time_to_sleep) / 2;
		if (think_time < 0)
			think_time = 0;
		if (think_time > 600)
			think_time = 200;
		if (think_time > 0)
			usleep(think_time * 1000);
	}
}

void	*ft_philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->n_philos % 2 == 1)
	{
		if (philo->id % 2 == 0)
			usleep(30000);
	}
	else if (philo->id % 2 == 1)
		ft_usleep(philo->data->time_to_eat / 2);
	while (!ft_check_dead(philo->data))
	{
		ft_eat(philo);
		if (philo->data->n_times_eat > 0
			&& philo->count_meals >= philo->data->n_times_eat)
			break ;
		ft_sleep(philo);
		ft_think(philo);
	}
	return (NULL);
}
