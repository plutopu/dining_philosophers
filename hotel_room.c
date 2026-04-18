/* ************************************************************************** */
/*                                                                            */
/*                                                     #####        #####     */
/*   hotel_room.c                                      ######      ######     */
/*                                                     #######    #######     */
/*   By: mshulgin <mshulgin@student.codam.nl>          ### ####  #### ###     */
/*                                                     ###   ######   ###     */
/*   Created: 2025/11/11 17:39:35 by mshulgin          ###    ###     ###     */
/*   Updated: 2026/01/26 17:41:41 by mshulgin          ###            ###     */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	philos_checkin(t_setup *setup)
{
	unsigned int	i;

	i = 0;
	while (i < setup->quantity)
	{
		setup->philos[i].id = i;
		setup->philos[i].display_id = i + 1;
		setup->philos[i].setup = setup;
		setup->philos[i].last_fed = 0;
		setup->philos[i].times_ate = 0;
		pthread_mutex_init(&setup->philos[i].last_fed_m, NULL);
		pthread_mutex_init(&setup->philos[i].times_ate_m, NULL);
		writing(setup, 'm', i);
		i++;
	}
}

void	sleeping(t_setup *setup, unsigned int i)
{
	writing(setup, 's', i);
	tardis(setup, setup->time_to_sleep);
}

void	thinking(t_setup *setup, unsigned int i)
{
	unsigned int	margin;
	unsigned int	think_time;

	writing(setup, 't', i);
	if (setup->quantity % 2 == 1)
	{
		margin = setup->time_to_die
			- (setup->time_to_eat + setup->time_to_sleep);
		think_time = setup->time_to_eat / 2;
		if (margin < 20)
			return ;
		else if (margin < 100)
			think_time = 1;
		else
			think_time = (setup->time_to_eat
					+ setup->time_to_sleep) / setup->quantity;
		tardis(setup, think_time);
	}
}

void	routine_loop(t_setup *setup, unsigned int i)
{
	while (1)
	{
		pthread_mutex_lock(&setup->stop_m);
		if (setup->stop_flag)
		{
			pthread_mutex_unlock(&setup->stop_m);
			break ;
		}
		pthread_mutex_unlock(&setup->stop_m);
		if (setup->min_amount_of_meals && setup->philos[i].times_ate
			>= setup->min_amount_of_meals)
			break ;
		eating(setup, i);
		sleeping(setup, i);
		thinking(setup, i);
	}
}

void	*routines(void *arg)
{
	t_philo			*philo;
	t_setup			*setup;
	unsigned int	i;

	philo = (t_philo *)arg;
	setup = philo->setup;
	i = philo->id;
	pthread_mutex_lock(&setup->start);
	pthread_mutex_unlock(&setup->start);
	pthread_mutex_lock(&philo->last_fed_m);
	philo->last_fed = hourglass(setup);
	pthread_mutex_unlock(&philo->last_fed_m);
	if (i % 2 == 1)
		tardis(setup, setup->time_to_eat / 2);
	routine_loop(setup, i);
	return (NULL);
}
