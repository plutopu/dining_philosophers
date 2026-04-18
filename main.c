/* ************************************************************************** */
/*                                                                            */
/*                                                     #####        #####     */
/*   main.c                                            ######      ######     */
/*                                                     #######    #######     */
/*   By: mshulgin <mshulgin@student.codam.nl>          ### ####  #### ###     */
/*                                                     ###   ######   ###     */
/*   Created: 2025/11/11 17:34:55 by mshulgin          ###    ###     ###     */
/*   Updated: 2026/01/26 12:39:17 by mshulgin          ###            ###     */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

unsigned int	ph_atoi(const char *arg)
{
	long long		result;
	unsigned int	i;

	i = 0;
	result = 0;
	while (arg[i])
	{
		result = result * 10 + (arg[i] - '0');
		if (result > INT_MAX)
			return (UINT_MAX);
		i++;
	}
	return (result);
}

int	ft_isnum(char *arg)
{
	int	c;

	c = 0;
	while (arg[c])
	{
		if (!(arg[c] >= '0' && arg[c] <= '9'))
			return (0);
		c++;
	}
	return (1);
}

int	args_check(char *arg)
{
	if (!(ft_isnum(arg)) || ph_atoi(arg) > INT_MAX || ph_atoi(arg) == 0)
	{
		printf("Arguments should be positive numbers between 0 and INT_MAX\n");
		return (0);
	}
	return (1);
}

int	input_handler(int ac, char **av)
{
	int	i;

	i = 1;
	if (ac < 5 || ac > 6)
	{
		printf("Required arguments: the number of philosophers, "
			"time to die, to eat,"
			"to sleep in ms. Optional: number of times to eat.\n" );
		return (0);
	}
	else
	{
		while (i < ac)
		{
			if (!args_check(av[i]))
				return (0);
			i++;
		}
	}
	return (1);
}

int	main(int ac, char **av)
{
	t_setup	setup;

	setup_init_to_zero(&setup);
	if (!input_handler(ac, av))
		return (1);
	if (!setup_of_setup(&setup, av))
		return (1);
	simulation_run(&setup);
	concierge_room(&setup);
	cleaning_service(&setup);
	return (0);
}
