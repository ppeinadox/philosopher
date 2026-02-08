/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ppeinado <ppeinado@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 17:15:00 by ppeinado          #+#    #+#             */
/*   Updated: 2026/02/06 17:15:00 by ppeinado         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	ft_get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	tv.tv_sec *= 1000;
	tv.tv_usec /= 1000;
	return (tv.tv_sec + tv.tv_usec);
}

void	ft_usleep(long time_in_ms)
{
	long	start;
	long	target;

	start = ft_get_time();
	target = start + time_in_ms;
	while (ft_get_time() < target)
		usleep(500);
}
