/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   auxil.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ppeinado <ppeinado@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 17:15:00 by ppeinado          #+#    #+#             */
/*   Updated: 2026/02/06 17:15:00 by ppeinado         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_isspace(int c)
{
	if ((c >= 9 && c <= 13) || c == 32)
		return (1);
	return (0);
}

int	ft_isdigit(char a)
{
	if (a >= '0' && a <= '9')
		return (1);
	return (0);
}

int	ft_atou(char *str)
{
	int	result;

	result = 0;
	while (ft_isspace(*str))
		str++;
	if (*str == '-')
		return (-1);
	if (*str == '+')
		str++;
	while (ft_isdigit(*str))
	{
		result = (*str - '0') + 10 * result;
		str++;
	}
	if (*str == '\0')
		return (result);
	return (-1);
}
