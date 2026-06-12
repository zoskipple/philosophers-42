#include "philo.h"

void	print_status(t_philo *philo, char *status)
{
	long	timestamp;

	pthread_mutex_lock(&philo->data->write_lock);
	if (is_simulation_active(philo->data))
	{
		timestamp = get_time() - philo->data->start_time;
		printf("%ld %d %s\n", timestamp, philo->id, status);
	}
	pthread_mutex_unlock(&philo->data->write_lock);
}

long	get_time(void)
{
	struct timeval	time;

	if (gettimeofday(&time, NULL) == -1)
		return (-1);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

void	ft_usleep(t_data *data, long ms)
{
	long	start;

	start = get_time();
	while (is_simulation_active(data) && (get_time() - start) < ms)
		usleep(500);
}

int	is_simulation_active(t_data *data)
{
	int	active;

	active = 1;
	pthread_mutex_lock(&data->dead_lock);
	if (data->died == 1)
		active = 0;
	pthread_mutex_unlock(&data->dead_lock);
	return (active);
}
