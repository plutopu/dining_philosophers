/* ************************************************************************** */
/*                                                                            */
/*                                                     #####        #####     */
/*   kitchen.c                                         ######      ######     */
/*                                                     #######    #######     */
/*   By: mshulgin <mshulgin@student.codam.nl>          ### ####  #### ###     */
/*                                                     ###   ######   ###     */
/*   Created: 2026/01/22 13:02:37 by mshulgin          ###    ###     ###     */
/*   Updated: 2026/01/26 12:37:40 by mshulgin          ###            ###     */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	phork_destroy(t_setup *setup, int count)
{
	int	j;

	j = 0;
	while (j < count)
	{
		pthread_mutex_destroy(&setup->phork[j]);
		pthread_mutex_destroy(&setup->philos[j].last_fed_m);
		pthread_mutex_destroy(&setup->philos[j].times_ate_m);
		j++;
	}
}

void	phork_deploy(t_setup *setup, unsigned int i)
{
	if (pthread_mutex_init(&setup->phork[i], NULL) != 0)
		phork_destroy(setup, i);
}

void	phorking(t_setup *setup, unsigned int first_fork,
	unsigned int second_fork, unsigned int i)
{
	pthread_mutex_lock(&setup->phork[first_fork]);
	writing(setup, 'f', i);
	pthread_mutex_lock(&setup->phork[second_fork]);
	writing(setup, 'f', i);
	writing(setup, 'e', i);
	pthread_mutex_lock(&setup->philos[i].last_fed_m);
	setup->philos[i].last_fed = hourglass(setup);
	pthread_mutex_unlock(&setup->philos[i].last_fed_m);
	tardis(setup, setup->time_to_eat);
	pthread_mutex_unlock(&setup->phork[first_fork]);
	pthread_mutex_unlock(&setup->phork[second_fork]);
	if (setup->quantity > 100 && setup->quantity % 2 == 0)
		usleep(100);
	pthread_mutex_lock(&setup->philos[i].times_ate_m);
	setup->philos[i].times_ate += 1;
	pthread_mutex_unlock(&setup->philos[i].times_ate_m);
	pthread_mutex_lock(&setup->total_snacks_m);
	setup->total_times_ate += 1;
	pthread_mutex_unlock(&setup->total_snacks_m);
}

void	dinner_for_one(t_setup *setup)
{
	if (setup->quantity == 1)
	{
		pthread_mutex_lock(&setup->phork[0]);
		writing(setup, 'f', 0);
		while (1)
		{
			pthread_mutex_lock(&setup->stop_m);
			if (setup->stop_flag)
			{
				pthread_mutex_unlock(&setup->stop_m);
				break ;
			}
			pthread_mutex_unlock(&setup->stop_m);
			usleep(1000);
		}
		pthread_mutex_unlock(&setup->phork[0]);
		return ;
	}
}

/** Distributes forks based on a philosopher having odd or
 * even id, then calls the function that handles forks, eating and writing.
 */
void	eating(t_setup *setup, unsigned int i)
{
	unsigned int	left_fork;
	unsigned int	right_fork;
	unsigned int	first_fork;
	unsigned int	second_fork;
	int				local_stop;

	if (setup->quantity == 1)
		dinner_for_one(setup);
	right_fork = i;
	left_fork = ((int)i - 1 + setup->quantity) % setup->quantity;
	if (i == 0)
	{
		first_fork = right_fork;
		second_fork = left_fork;
	}
	else
	{
		first_fork = left_fork;
		second_fork = right_fork;
	}
	pthread_mutex_lock(&setup->stop_m);
	local_stop = setup->stop_flag;
	pthread_mutex_unlock(&setup->stop_m);
	if (local_stop == 0)
		phorking(setup, first_fork, second_fork, i);
}
