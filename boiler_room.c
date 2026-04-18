/* ************************************************************************** */
/*                                                                            */
/*                                                     #####        #####     */
/*   boiler_room.c                                     ######      ######     */
/*                                                     #######    #######     */
/*   By: mshulgin <mshulgin@student.codam.nl>          ### ####  #### ###     */
/*                                                     ###   ######   ###     */
/*   Created: 2026/01/22 13:26:22 by mshulgin          ###    ###     ###     */
/*   Updated: 2026/01/26 17:33:42 by mshulgin          ###            ###     */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* Fork-mutexes are set up and the simulation starts*/
void	simulation_run(t_setup *setup)
{
	unsigned int	i;

	i = 0;
	pthread_mutex_lock(&setup->start);
	while (i < setup->quantity)
	{
		phork_deploy(setup, i);
		i++;
	}
	philos_checkin(setup);
	setup->start_time = hourglass(setup);
	i = 0;
	while (i < setup->quantity)
	{
		if (pthread_create(&setup->philos[i].thread_id, NULL,
				routines, &setup->philos[i]) != 0)
		{
			phork_destroy(setup, i);
			printf("Thread creation error\n");
			return ;
		}
		i++;
	}
	pthread_mutex_unlock(&setup->start);
}

int	setup_of_setup(t_setup *setup, char **av)
{
	setup->quantity = ph_atoi(av[1]);
	if (setup->quantity > MAX_PH)
	{
		printf("That's too many philosophers\n");
		return (0);
	}
	record_times(setup, av);
	setup->total_times_ate = 0;
	setup->stop_flag = 0;
	if (!support_mutex_setup(setup))
	{
		printf("Mutex error\n");
		return (0);
	}
	return (1);
}

/* All the supporting mutexes are set up and checked for failure */
int	support_mutex_setup(t_setup *setup)
{
	if (pthread_mutex_init(&setup->stop_m, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&setup->pen_m, NULL) != 0)
	{
		pthread_mutex_destroy(&setup->stop_m);
		return (0);
	}
	if (pthread_mutex_init(&setup->start, NULL) != 0)
	{
		pthread_mutex_destroy(&setup->stop_m);
		pthread_mutex_destroy(&setup->pen_m);
		return (0);
	}
	if (pthread_mutex_init(&setup->total_snacks_m, NULL) != 0)
	{
		pthread_mutex_destroy(&setup->stop_m);
		pthread_mutex_destroy(&setup->pen_m);
		pthread_mutex_destroy(&setup->start);
		return (0);
	}
	return (1);
}

void	setup_init_to_zero(t_setup *setup)
{
	unsigned int	i;

	i = 0;
	setup->quantity = 0;
	setup->time_to_die = 0;
	setup->time_to_eat = 0;
	setup->time_to_sleep = 0;
	setup->min_amount_of_meals = 0;
	setup->total_times_ate = 0;
	setup->start_time = 0;
	setup->stop_flag = 0;
	while (i < MAX_PH)
	{
		setup->philos[i].id = 0;
		setup->philos[i].display_id = 0;
		setup->philos[i].last_fed = 0;
		setup->philos[i].times_ate = 0;
		i++;
	}
}
