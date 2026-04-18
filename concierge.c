/* ************************************************************************** */
/*                                                                            */
/*                                                     #####        #####     */
/*   concierge.c                                       ######      ######     */
/*                                                     #######    #######     */
/*   By: mshulgin <mshulgin@student.codam.nl>          ### ####  #### ###     */
/*                                                     ###   ######   ###     */
/*   Created: 2026/01/22 13:00:53 by mshulgin          ###    ###     ###     */
/*   Updated: 2026/01/26 17:33:42 by mshulgin          ###            ###     */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int		someome_died(t_setup *setup);
int		all_ate_enough(t_setup *setup);

void	cleaning_service(t_setup *setup)
{
	phork_destroy(setup, setup->quantity);
	pthread_mutex_destroy(&setup->start);
	pthread_mutex_destroy(&setup->stop_m);
	pthread_mutex_destroy(&setup->pen_m);
}

int	one_doomed_philosopher(t_setup *setup)
{
	if (setup->quantity == 1)
	{
		if (pthread_join(setup->philos[0].thread_id, NULL) != 0)
			cleaning_service(setup);
		return (1);
	}
	return (0);
}

int	all_ate_enough(t_setup *setup)
{
	unsigned int	i;

	i = 0;
	if (!setup->min_amount_of_meals)
		return (0);
	while (i < setup->quantity)
	{
		pthread_mutex_lock(&setup->philos[i].times_ate_m);
		if (setup->philos[i].times_ate < setup->min_amount_of_meals)
		{
			pthread_mutex_unlock(&setup->philos[i].times_ate_m);
			return (0);
		}
		pthread_mutex_unlock(&setup->philos[i].times_ate_m);
		i++;
	}
	return (1);
}

int	someome_died(t_setup *setup)
{
	unsigned int	i;
	unsigned int	now;
	unsigned int	time_since_meal;

	i = 0;
	now = hourglass(setup);
	while (i < setup->quantity)
	{
		pthread_mutex_lock(&setup->philos[i].last_fed_m);
		time_since_meal = now - setup->philos[i].last_fed;
		pthread_mutex_unlock(&setup->philos[i].last_fed_m);
		if (time_since_meal > setup->time_to_die)
		{
			pthread_mutex_lock(&setup->stop_m);
			pthread_mutex_lock(&setup->pen_m);
			printf("%d %d died\n", hourglass(setup),
				setup->philos[i].display_id);
			setup->stop_flag = 1;
			pthread_mutex_unlock(&setup->pen_m);
			pthread_mutex_unlock(&setup->stop_m);
			return (1);
		}
		i++;
	}
	return (0);
}

/** Monitors if philosophers ate enough times or died,
 * takes care of one philosopher and
 * calls cleaning function when needed.
 */
void	concierge_room(t_setup *setup)
{
	unsigned int	i;

	i = 0;
	while (1)
	{
		if (someome_died(setup) || all_ate_enough(setup))
		{
			pthread_mutex_lock(&setup->stop_m);
			setup->stop_flag = 1;
			pthread_mutex_unlock(&setup->stop_m);
			break ;
		}
		usleep(1000);
	}
	if (one_doomed_philosopher(setup))
		return ;
	while (i < setup->quantity)
	{
		if (pthread_join(setup->philos[i].thread_id, NULL) != 0)
		{
			cleaning_service(setup);
			return ;
		}
		i++;
	}
}
