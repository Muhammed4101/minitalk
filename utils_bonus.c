/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muharsla <muharsla@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 11:31:08 by muharsla          #+#    #+#             */
/*   Updated: 2026/12/10 19:22:32 by muharsla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

size_t	ft_strlen(const char *str)
{
	size_t	len;

	len = 0;
	while (str[len])
		len++;
	return (len);
}

void	ft_putstr_fd(const char *str, int fd)
{
	write(fd, str, ft_strlen(str));
}

void	ft_putnbr_fd(long nbr, int fd)
{
	char	digit;

	if (nbr < 0)
	{
		write(fd, "-", 1);
		nbr = -nbr;
	}
	if (nbr >= 10)
		ft_putnbr_fd(nbr / 10, fd);
	digit = '0' + nbr % 10;
	write(fd, &digit, 1);
}

pid_t	ft_parse_pid(const char *str)
{
	long	pid;
	int		i;

	if (!str[0])
		return (-1);
	pid = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		pid = pid * 10 + (str[i] - '0');
		if (pid > 2147483647)
			return (-1);
		i++;
	}
	if (pid <= 0)
		return (-1);
	return ((pid_t)pid);
}

int	ft_error(const char *msg)
{
	ft_putstr_fd(msg, 2);
	return (1);
}
