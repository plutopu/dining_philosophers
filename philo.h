/* ************************************************************************** */
/*                                                                            */
/*                                                     #####        #####     */
/*   philo.h                                           ######      ######     */
/*                                                     #######    #######     */
/*   By: mshulgin <mshulgin@student.codam.nl>          ### ####  #### ###     */
/*                                                     ###   ######   ###     */
/*   Created: 2025/11/11 17:34:53 by mshulgin          ###    ###     ###     */
/*   Updated: 2026/01/26 17:33:42 by mshulgin          ###            ###     */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <sys/time.h>
# include <pthread.h>
# include <limits.h>
# define MAX_PH 200

typedef struct s_philo
{
	pthread_t		thread_id;
	unsigned int	id;
	unsigned int	display_id;
	unsigned int	last_fed;
	unsigned int	times_ate;
	struct s_setup	*setup;
	pthread_mutex_t	last_fed_m;
	pthread_mutex_t	times_ate_m;
}	t_philo;

typedef struct s_setup
{
	t_philo			philos[MAX_PH];
	pthread_mutex_t	phork[MAX_PH];
	unsigned int	quantity;
	unsigned int	time_to_die;
	unsigned int	time_to_eat;
	unsigned int	time_to_sleep;
	unsigned int	min_amount_of_meals;
	unsigned int	total_times_ate;
	int				start_time;
	pthread_mutex_t	start;
	int				stop_flag;
	pthread_mutex_t	stop_m;
	pthread_mutex_t	pen_m;
	pthread_mutex_t	total_snacks_m;
}	t_setup;

int				hourglass(t_setup *setup);
void			tardis(t_setup *setup, unsigned int ms);
void			writing(t_setup *setup, char flag, unsigned int id);
unsigned int	ph_atoi(const char *arg);
void			record_times(t_setup *setup, char **av);
void			philos_checkin(t_setup *setup);
void			*routines(void *arg);
void			simulation_run(t_setup *setup);
void			concierge_room(t_setup *setup);
void			cleaning_service(t_setup *setup);
void			eating(t_setup *setup, unsigned int i);
void			phork_deploy(t_setup *setup, unsigned int i);
void			phork_destroy(t_setup *setup, int count);
int				setup_of_setup(t_setup *setup, char **av);
void			setup_init_to_zero(t_setup *setup);
int				support_mutex_setup(t_setup *setup);

#endif