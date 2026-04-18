/* ************************************************************************** */
/*                                                                            */
/*                                                     #####        #####     */
/*   timekeeping.c                                     ######      ######     */
/*                                                     #######    #######     */
/*   By: mshulgin <mshulgin@student.codam.nl>          ### ####  #### ###     */
/*                                                     ###   ######   ###     */
/*   Created: 2026/01/22 13:06:34 by mshulgin          ###    ###     ###     */
/*   Updated: 2026/01/26 17:33:42 by mshulgin          ###            ###     */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	hourglass(t_setup *setup)
{
	struct timeval	tv;
	int				time;

	gettimeofday(&tv, NULL);
	time = (tv.tv_usec / 1000) + (tv.tv_sec * 1000);
	return (time - setup->start_time);
}

/** Custom sleep-like function monitores how much time has passed. */
void	tardis(t_setup *setup, unsigned int ms)
{
	struct timeval	start;
	struct timeval	current;
	unsigned int	passed;

	gettimeofday(&start, NULL);
	while (1)
	{
		gettimeofday(&current, NULL);
		passed = (current.tv_sec - start.tv_sec) * 1000
			+ (current.tv_usec - start.tv_usec) / 1000;
		if (passed >= ms)
			break ;
		pthread_mutex_lock(&setup->stop_m);
		if (setup->stop_flag == 1)
		{
			pthread_mutex_unlock(&setup->stop_m);
			return ;
		}
		pthread_mutex_unlock(&setup->stop_m);
		usleep(500);
	}
}

void	record_times(t_setup *setup, char **av)
{
	setup->time_to_die = ph_atoi(av[2]);
	setup->time_to_eat = ph_atoi(av[3]);
	setup->time_to_sleep = ph_atoi(av[4]);
	setup->start_time = 0;
	if (av[5])
		setup->min_amount_of_meals = ph_atoi(av[5]);
}

void	writing(t_setup *setup, char flag, unsigned int id)
{
	pthread_mutex_lock(&setup->stop_m);
	if (setup->stop_flag == 1)
	{
		pthread_mutex_unlock(&setup->stop_m);
		return ;
	}
	pthread_mutex_unlock(&setup->stop_m);
	pthread_mutex_lock(&setup->pen_m);
	if (flag == 'f')
		printf("%d %d has taken a fork\n", hourglass(setup),
			setup->philos[id].display_id);
	else if (flag == 'e')
		printf("%d %d is eating\n", hourglass(setup),
			setup->philos[id].display_id);
	else if (flag == 't')
		printf("%d %d is thinking\n", hourglass(setup),
			setup->philos[id].display_id);
	else if (flag == 's')
		printf("%d %d is sleeping\n", hourglass(setup),
			setup->philos[id].display_id);
	pthread_mutex_unlock(&setup->pen_m);
}
