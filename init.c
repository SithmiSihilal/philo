/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: siellage <siellage@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 10:51:26 by siellage          #+#    #+#             */
/*   Updated: 2026/02/03 12:05:56 by siellage         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_core(t_core *core, int argc, char **argv)
{
	if (argc < 5 || argc > 6)
		return (raise_error("Invalid argument count\n"));
	core->philo_nbr = ft_atoi(*(++argv));
	if (core->philo_nbr <= 0)
		return (raise_error("Invalid philo count\n"));
	core->time_to_die = ft_atoi(*(++argv));
	if (core->time_to_die <= 0)
		return (raise_error("Invalid time\n"));
	core->time_to_eat = ft_atoi(*(++argv));
	if (core->time_to_eat <= 0)
		return (raise_error("Invalid time\n"));
	core->time_to_sleep = ft_atoi(*(++argv));
	if (core->time_to_sleep <= 0)
		return (raise_error("Invalid time\n"));
	if (argc == 6)
		core->must_eat = ft_atoi(*(++argv));
	else
		core->must_eat = 0;
	if (argc == 6 && core->must_eat <= 0)
		return (raise_error("Invalid eat count\n"));
	init_core_ext(core);
	return (0);
}

void	init_mutexes(t_core *core)
{
	int				index;
	int				count;
	pthread_mutex_t	*t_mutex;

	index = -1;
	count = core->philo_nbr;
	t_mutex = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t) * (count + 3));
	core->mutexes = t_mutex;
	while (++index < count)
		pthread_mutex_init(t_mutex++, NULL);
	core->pr_mtx = &core->mutexes[core->philo_nbr];
	pthread_mutex_init(core->pr_mtx, NULL);
	core->ch_mtx = &core->mutexes[core->philo_nbr + 1];
	pthread_mutex_init(core->ch_mtx, NULL);
	core->dt_mtx = &core->mutexes[core->philo_nbr + 2];
	pthread_mutex_init(core->dt_mtx, NULL);
}

void	init_philos(t_core *core)
{
	int	index;

	core->philos = NULL;
	index = 0;
	while (index++ < core->philo_nbr)
		create_new_philo(core);
}

void	create_new_philo(t_core *core)
{
	t_philos	*temp;
	t_philos	*new_philo;

	new_philo = malloc(sizeof(t_philos));
	if (!new_philo)
		return ;
	memset(new_philo, 0, sizeof(t_philos));
	new_philo->philo_id = ++core->next_philo_id;
	new_philo->core = core;
	new_philo->l_chopstick = &core->mutexes[new_philo->philo_id - 1];
	new_philo->r_chopstick
		= &core->mutexes[new_philo->philo_id % core->philo_nbr];
	if (new_philo->philo_id == core->philo_nbr)
		new_philo->l_chopstick = &core->mutexes[0];
	if (new_philo->philo_id == core->philo_nbr)
		new_philo->r_chopstick = &core->mutexes[new_philo->philo_id - 1];
	if (!core->philos)
		core->philos = new_philo;
	else
	{
		temp = core->philos;
		while (temp->next)
			temp = temp->next;
		temp->next = new_philo;
	}
}

void	destroy_core(t_core *core)
{
	pthread_mutex_t	*t_mutex;
	int				index;
	t_philos		*t_philo;

	t_mutex = core->mutexes;
	index = -1;
	while (++index < core->philo_nbr + 3)
		pthread_mutex_destroy(t_mutex++);
	free(core->mutexes);
	if (!core->philos)
		return ;
	while (core->philos)
	{
		t_philo = core->philos->next;
		free(core->philos);
		core->philos = t_philo;
	}
}
