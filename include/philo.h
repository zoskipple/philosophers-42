#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_philo
{
	pthread_t		thread;
	int				id;
	int				meals_eaten;
	long			last_meal;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	int				number_of_philosophers;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				number_of_meals;
	int				died;
	long			start_time;
	pthread_mutex_t	write_lock;
	pthread_mutex_t	dead_lock;
	pthread_mutex_t	*forks;
	t_philo			*philos;
}	t_data;

long	ft_atoi(const char *str);
long	get_time(void);
int		is_simulation_active(t_data *data);
void	ft_usleep(t_data *data, long ms);
void	print_status(t_philo *philo, char *status);
void	*philosopher_routine(void *pointer);
void	philo_think(t_philo *philo);
void	philo_sleep(t_philo *philo);
void	philo_eat(t_philo *philo);
void	monitor_simulation(t_data *data);
int		init_simulation(t_data *data);
int		start_simulation(t_data *data);
void	destroy_simulation(t_data *data);

#endif
