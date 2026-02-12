/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: siellage <siellage@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/11 14:41:14 by siellage          #+#    #+#             */
/*   Updated: 2026/01/11 14:50:33 by siellage         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_core_ext(t_core *core)
{
	core->status = ALIVE;
	core->full_philos = 0;
	core->next_philo_id = 0;
	core->philos = NULL;
	init_mutexes(core);
	init_philos(core);
	return (0);
}
