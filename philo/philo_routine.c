/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agoudet- <agoudet-@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/23 19:19:14 by agoudet-          #+#    #+#             */
/*   Updated: 2026/12/09 20:29:30 by agoudet-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	take_forks(t_philo *philo);

static void	eat(t_philo *philo);

bool	simulation_is_running(t_data *data)
{
	pthread_mutex_lock(&data->state_lock);
	if (data->running)
	{
		pthread_mutex_unlock(&data->state_lock);
		return (true);
	}
	else
	{
		pthread_mutex_unlock(&data->state_lock);
		return (false);
	}
}

void	*philo_routine(void *arg)
{
	t_philo		*philo;
	t_data		*data;
	t_time_msec	time_to_sleep;

	philo = (t_philo *)arg;
	data = philo->data;
	time_to_sleep = data->time_to_sleep;
	while (simulation_is_running(data))
	{
		take_forks(philo);
		eat(philo);
		pthread_mutex_lock(&data->state_lock);
		philo->meals_eaten++;
		pthread_mutex_unlock(&data->state_lock);
		if (!simulation_is_running(data))
			break ;
		print_status(philo, "is sleeping");
		ft_usleep(time_to_sleep);
		print_status(philo, "is thinking");
		if (data->number_of_philosophers % 2 != 0)
			ft_usleep(1);
	}
	return (NULL);
}

// Asynchronous fork acquisition logic:
// -----------------------------------
// For philosophers with even-numbered IDs, a short pause of 10 ms is enforced
// so that odd-numbered philosophers start taking forks first, preventing
// deadlocks due to circular wait.

static void	take_forks(t_philo *philo)
{
	unsigned int	total_philos;
	bool			id_is_even;

	total_philos = philo->data->number_of_philosophers;
	id_is_even = philo->id % 2 == 0;
	if (id_is_even)
		ft_usleep(10);
	if (philo->id == total_philos)
	{
		pthread_mutex_lock(philo->right_fork);
		print_status(philo, "has taken a fork");
		pthread_mutex_lock(philo->left_fork);
		print_status(philo, "has taken a fork");		
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		print_status(philo, "has taken a fork");
		pthread_mutex_lock(philo->right_fork);
		print_status(philo, "has taken a fork");
	}
}

static void	eat(t_philo *philo)
{
	t_time_msec	time_to_eat;

	time_to_eat = philo->data->time_to_eat;
	pthread_mutex_lock(&philo->data->state_lock);
	philo->last_meal_time = get_time_in_ms();
	pthread_mutex_unlock(&philo->data->state_lock);
	print_status(philo, "is eating");
	ft_usleep(time_to_eat);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);	
}

// Routine version for case of only 1 philosopher
void	*one_philo_routine(void *arg)
{
	t_data		*data;
	t_philo		*philo;

	data = (t_data *)arg;
	philo = &data->philos[0];
	pthread_mutex_lock(philo->left_fork);
	print_status(philo, "has taken a fork");
	ft_usleep(data->time_to_die);
	print_status(philo, "died");
	pthread_mutex_unlock(philo->left_fork);
	return (NULL);
}
