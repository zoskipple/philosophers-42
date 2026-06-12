#include "philo.h"

static void	init_one_philo(t_data *data, int i)
{
	int	next;

	next = (i + 1) % data->number_of_philosophers;
	pthread_mutex_init(&data->forks[i], NULL);
	data->philos[i].id = i + 1;
	data->philos[i].meals_eaten = 0;
	data->philos[i].data = data;
	data->philos[i].left_fork = &data->forks[i];
	data->philos[i].right_fork = &data->forks[next];
}

int	init_simulation(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t)
			* data->number_of_philosophers);
	if (!data->forks)
		return (1);
	data->philos = malloc(sizeof(t_philo) * data->number_of_philosophers);
	if (!data->philos)
	{
		free(data->forks);
		data->forks = NULL;
		return (1);
	}
	pthread_mutex_init(&data->write_lock, NULL);
	pthread_mutex_init(&data->dead_lock, NULL);
	i = -1;
	while (++i < data->number_of_philosophers)
		init_one_philo(data, i);
	return (0);
}

static int	create_failed(t_data *data, int created)
{
	int	i;

	pthread_mutex_lock(&data->dead_lock);
	data->died = 1;
	pthread_mutex_unlock(&data->dead_lock);
	i = -1;
	while (++i < created)
		pthread_join(data->philos[i].thread, NULL);
	return (1);
}

int	start_simulation(t_data *data)
{
	int	i;

	data->start_time = get_time();
	i = -1;
	while (++i < data->number_of_philosophers)
	{
		data->philos[i].last_meal = data->start_time;
		if (pthread_create(&data->philos[i].thread, NULL,
				&philosopher_routine, &data->philos[i]) != 0)
			return (create_failed(data, i));
	}
	monitor_simulation(data);
	i = -1;
	while (++i < data->number_of_philosophers)
		pthread_join(data->philos[i].thread, NULL);
	return (0);
}

void	destroy_simulation(t_data *data)
{
	int	i;

	i = -1;
	while (++i < data->number_of_philosophers)
		pthread_mutex_destroy(&data->forks[i]);
	pthread_mutex_destroy(&data->write_lock);
	pthread_mutex_destroy(&data->dead_lock);
	if (data->forks)
		free(data->forks);
	if (data->philos)
		free(data->philos);
}
