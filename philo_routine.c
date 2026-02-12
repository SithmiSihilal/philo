/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: siellage <siellage@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 10:51:45 by siellage          #+#    #+#             */
/*   Updated: 2026/02/03 12:25:23 by siellage         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	start_simulation(t_core *core)
{
	t_philos	*philos;

	philos = core->philos;
	while (philos)
	{
		philos->last_eat_time = get_current_time();
		philos->begin_time = philos->last_eat_time;
		pthread_create(&philos->thread_id, NULL,
			&philo_routine, (void *)philos);
		philos = philos->next;
	}
	track_philos((void *)core);
	philos = core->philos;
	while (philos)
	{
		pthread_join(philos->thread_id, NULL);
		philos = philos->next;
	}
}

void	*philo_routine(void *arg)
{
	t_philos	*philo;

	philo = (t_philos *)arg;
	if (philo->core->philo_nbr == 1)
	{
		pthread_mutex_lock(philo->r_chopstick);
		print_msg(philo, FORK_MSG, BLUE, 0);
		pthread_mutex_unlock(philo->r_chopstick);
		return (NULL);
	}
	if (philo->philo_id % 2)
		my_sleep(1);
	while (1)
	{
		if (philo_cycle(philo))
			break ;
	}
	return (NULL);
}
