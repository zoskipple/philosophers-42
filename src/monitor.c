#include "philo.h"

static int	philo_died(t_philo *philo)
{
	long	now;

	pthread_mutex_lock(&philo->data->dead_lock);
	now = get_time();
	if ((now - philo->last_meal) >= philo->data->time_to_die)
	{
		philo->data->died = 1;
		pthread_mutex_unlock(&philo->data->dead_lock);
		pthread_mutex_lock(&philo->data->write_lock);
		printf("%ld %d died\n", now - philo->data->start_time, philo->id);
		pthread_mutex_unlock(&philo->data->write_lock);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->dead_lock);
	return (0);
}

static int	all_ate_enough(t_data *data)
{
	int	i;
	int	all_ate;

	if (data->number_of_meals < 0)
		return (0);
	all_ate = 1;
	pthread_mutex_lock(&data->dead_lock);
	i = -1;
	while (++i < data->number_of_philosophers)
		if (data->philos[i].meals_eaten < data->number_of_meals)
			all_ate = 0;
	if (all_ate)
		data->died = 1;
	pthread_mutex_unlock(&data->dead_lock);
	return (all_ate);
}

void	monitor_simulation(t_data *data)
{
	int	i;

	while (1)
	{
		i = -1;
		while (++i < data->number_of_philosophers)
			if (philo_died(&data->philos[i]))
				return ;
		if (all_ate_enough(data))
			return ;
		usleep(1000);
	}
}
