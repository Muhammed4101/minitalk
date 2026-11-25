/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muharsla <muharsla@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 11:29:35 by muharsla          #+#    #+#             */
/*   Updated: 2026/12/10 19:50:42 by muharsla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

static volatile sig_atomic_t	g_ack = 0;

static void	handle_ack(int signum)
{
	if (signum == SIGUSR2)
		g_ack = ACK_MESSAGE;
	else
		g_ack = ACK_BIT;
}

static int	send_bit(pid_t pid, int bit)
{
	int	waited;
	int	signum;

	g_ack = 0;
	signum = SIGUSR1;
	if (bit)
		signum = SIGUSR2;
	if (kill(pid, signum) == -1)
		return (0);
	waited = 0;
	while (!g_ack)
	{
		if (waited >= ACK_TIMEOUT)
			return (0);
		usleep(ACK_POLL_US);
		waited++;
	}
	return (1);
}

static int	send_char(pid_t pid, unsigned char c)
{
	int	bit;

	bit = 7;
	while (bit >= 0)
	{
		if (!send_bit(pid, (c >> bit) & 1))
			return (0);
		bit--;
	}
	return (1);
}

static int	send_message(pid_t pid, const char *msg)
{
	size_t	i;

	i = 0;
	while (msg[i])
	{
		if (!send_char(pid, (unsigned char)msg[i]))
			return (0);
		i++;
	}
	if (!send_char(pid, '\0'))
		return (0);
	return (g_ack == ACK_MESSAGE);
}

int	main(int argc, char **argv)
{
	struct sigaction	sa;
	pid_t				pid;

	if (argc != 3)
		return (ft_error("Usage: ./client_bonus <server_pid> <message>\n"));
	pid = ft_parse_pid(argv[1]);
	if (pid == -1 || kill(pid, 0) == -1)
		return (ft_error("Error: invalid server PID\n"));
	sa.sa_handler = handle_ack;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	sigaddset(&sa.sa_mask, SIGUSR1);
	sigaddset(&sa.sa_mask, SIGUSR2);
	if (sigaction(SIGUSR1, &sa, NULL) == -1
		|| sigaction(SIGUSR2, &sa, NULL) == -1)
		return (ft_error("Error: sigaction failed\n"));
	if (!send_message(pid, argv[2]))
		return (ft_error("Error: server is not responding\n"));
	ft_putstr_fd("Message received by the server (", 1);
	ft_putnbr_fd(ft_strlen(argv[2]), 1);
	ft_putstr_fd(" bytes).\n", 1);
	return (0);
}
