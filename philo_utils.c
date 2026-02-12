/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: siellage <siellage@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 10:51:52 by siellage          #+#    #+#             */
/*   Updated: 2026/02/03 12:22:22 by siellage         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	is_full(t_philos *philo)
{
	int		meals;

	if (!philo->core->must_eat)
		return (0);
	pthread_mutex_lock(philo->core->ch_mtx);
	meals = philo->eat_count;
	pthread_mutex_unlock(philo->core->ch_mtx);
	return (meals >= philo->core->must_eat);
}

void	*track_philos(void *arg)
{
	t_core		*core;
	t_philos	*philo;
	size_t		current_time;

	core = (t_core *)arg;
	while (1)
	{
		philo = core->philos;
		while (philo)
		{
			if (read_value(core->ch_mtx, &core->full_philos) == core->philo_nbr)
				return (NULL);
			pthread_mutex_lock(core->ch_mtx);
			current_time = get_current_time() - philo->last_eat_time;
			pthread_mutex_unlock(core->ch_mtx);
			if (!is_full(philo) && current_time > (size_t)core->time_to_die)
			{
				write_value(core->dt_mtx, &core->status, DEATH);
				return (print_msg(philo, DEATH_MSG, RED, 1), NULL);
			}
			philo = philo->next;
		}
		my_sleep(1);
	}
	return (NULL);
}

void	philo_cycle_forks(t_philos *philo)
{
	pthread_mutex_lock(philo->r_chopstick);
	print_msg(philo, FORK_MSG, BLUE, 0);
	pthread_mutex_lock(philo->l_chopstick);
	print_msg(philo, FORK_MSG, BLUE, 0);
	print_msg(philo, EAT_MSG, GREEN, 0);
	my_sleep(philo->core->time_to_eat);
	pthread_mutex_unlock(philo->l_chopstick);
	pthread_mutex_unlock(philo->r_chopstick);
}

int	philo_cycle(t_philos *philo)
{
	int	meals;

	philo_cycle_forks(philo);
	write_value(philo->core->ch_mtx, &philo->last_eat_time, get_current_time());
	pthread_mutex_lock(philo->core->ch_mtx);
	meals = ++philo->eat_count;
	pthread_mutex_unlock(philo->core->ch_mtx);
	if (meals == philo->core->must_eat)
	{
		pthread_mutex_lock(philo->core->ch_mtx);
		philo->core->full_philos++;
		pthread_mutex_unlock(philo->core->ch_mtx);
		return (1);
	}
	if (print_msg(philo, SLEEP_MSG, YELLOW, 0))
		return (1);
	my_sleep(philo->core->time_to_sleep);
	if (print_msg(philo, THINK_MSG, CYAN, 0))
		return (1);
	return (0);
}

int	print_msg(t_philos *philo, char *msg, char *cl, int e_wr)
{
	pthread_mutex_lock(philo->core->pr_mtx);
	philo->current_time = get_current_time() - philo->begin_time;
	if (read_value(philo->core->dt_mtx, &philo->core->status) == ALIVE || e_wr)
	{
		printf("%s%zu %d %s\n", cl, philo->current_time, philo->philo_id, msg);
		pthread_mutex_unlock(philo->core->pr_mtx);
		return (0);
	}
	pthread_mutex_unlock(philo->core->pr_mtx);
	return (1);
}
