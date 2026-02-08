/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ppeinado <ppeinado@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 17:15:00 by ppeinado          #+#    #+#             */
/*   Updated: 2026/02/06 17:15:00 by ppeinado         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <sys/time.h>

typedef struct s_data
{
	int				n_philos;
	long			time_to_eat;
	long			time_to_die;
	long			time_to_sleep;
	int				n_times_eat;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	dead_mutex;
	int				dead_flag;
	long			start_time;
}	t_data;

typedef struct s_philo
{
	int				id;
	pthread_t		thread;
	long			last_meal;
	int				count_meals;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	*left_fork;
	t_data			*data;
}	t_philo;

int				ft_isspace(int c);
int				ft_isdigit(char a);
int				ft_atou(char *str);

t_data			*ft_init_philo(char **argv, int argc);
t_philo			*ft_create_philos(t_data *data);
pthread_mutex_t	*ft_create_forks(int n);

long			ft_get_time(void);
void			ft_usleep(long time_in_ms);

void			*ft_philo_routine(void *arg);

void			ft_print_status(t_philo *philo, char *status);

void			*ft_monitor_routine(void *arg);

int				ft_check_dead(t_data *data);
void			ft_set_dead(t_data *data);

#endif
