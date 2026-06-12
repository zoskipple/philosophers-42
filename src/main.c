#include "philo.h"

static int	print_error(char *msg)
{
	printf("%s\n", msg);
	return (1);
}

static int	parse_args(t_data *data, int argc, char **argv)
{
	data->number_of_philosophers = (int)ft_atoi(argv[1]);
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	data->number_of_meals = -1;
	data->died = 0;
	data->forks = NULL;
	data->philos = NULL;
	if (argc == 6)
	{
		data->number_of_meals = (int)ft_atoi(argv[5]);
		if (data->number_of_meals < 0)
			return (1);
	}
	if (data->number_of_philosophers <= 0 || data->time_to_die <= 0
		|| data->time_to_eat <= 0 || data->time_to_sleep <= 0)
		return (1);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 5 && argc != 6)
		return (print_error("Error: wrong number of arguments"));
	if (parse_args(&data, argc, argv) != 0)
		return (print_error("Error: arguments must be positive integers"));
	if (init_simulation(&data) != 0)
		return (print_error("Error: initialization failed"));
	if (start_simulation(&data) != 0)
	{
		destroy_simulation(&data);
		return (print_error("Error: thread creation failed"));
	}
	destroy_simulation(&data);
	return (0);
}
