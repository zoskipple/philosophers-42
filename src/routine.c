#include "philo.h"

static void	*single_philo(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_status(philo, "has taken a fork");
	pthread_mutex_unlock(philo->left_fork);
	while (is_simulation_active(philo->data))
		usleep(500);
	return (NULL);
}

void	*philosopher_routine(void *pointer)
{
	t_philo	*philo;

	philo = (t_philo *)pointer;
	if (philo->data->number_of_philosophers == 1)
		return (single_philo(philo));
	if (philo->id % 2 == 0)
		ft_usleep(philo->data, philo->data->time_to_eat / 2);
	while (is_simulation_active(philo->data))
	{
		philo_eat(philo);
		if (!is_simulation_active(philo->data))
			break ;
		philo_sleep(philo);
		if (!is_simulation_active(philo->data))
			break ;
		philo_think(philo);
	}
	return (NULL);
}

void	philo_think(t_philo *philo)
{
	long	t_think;

	print_status(philo, "is thinking");
	if (philo->data->number_of_philosophers % 2 == 0)
		return ;
	t_think = philo->data->time_to_eat * 2 - philo->data->time_to_sleep;
	if (t_think < 0)
		t_think = 0;
	ft_usleep(philo->data, t_think / 2);
}

void	philo_sleep(t_philo *philo)
{
	print_status(philo, "is sleeping");
	ft_usleep(philo->data, philo->data->time_to_sleep);
}

void	philo_eat(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	first = philo->left_fork;
	second = philo->right_fork;
	if (philo->id % 2 == 0)
	{
		first = philo->right_fork;
		second = philo->left_fork;
	}
	pthread_mutex_lock(first);
	print_status(philo, "has taken a fork");
	pthread_mutex_lock(second);
	print_status(philo, "has taken a fork");
	print_status(philo, "is eating");
	pthread_mutex_lock(&philo->data->dead_lock);
	philo->last_meal = get_time();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->dead_lock);
	ft_usleep(philo->data, philo->data->time_to_eat);
	pthread_mutex_unlock(second);
	pthread_mutex_unlock(first);
}
