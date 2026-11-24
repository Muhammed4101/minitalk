/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muharsla <muharsla@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 11:30:25 by muharsla          #+#    #+#             */
/*   Updated: 2026/12/10 19:41:36 by muharsla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

static void	reset_state(t_server *state, pid_t client)
{
	state->client = client;
	state->byte = 0;
	state->bits = 0;
	state->utf8_len = 0;
	state->utf8_need = 0;
}

static int	accept_sender(t_server *state, pid_t sender)
{
	if (state->client == sender)
		return (1);
	if (state->client != 0 && kill(state->client, 0) == 0)
		return (0);
	if (state->client != 0)
		write(1, "\n", 1);
	reset_state(state, sender);
	return (1);
}

static int	process_byte(t_server *state)
{
	if (state->byte == '\0')
	{
		utf8_flush(state);
		write(1, "\n", 1);
		reset_state(state, 0);
		return (1);
	}
	utf8_push(state, state->byte);
	state->byte = 0;
	state->bits = 0;
	return (0);
}

static void	handle_signal(int signum, siginfo_t *info, void *context)
{
	static t_server	state;
	pid_t			sender;
	int				ack;

	(void)context;
	sender = info->si_pid;
	if (sender <= 0 || !accept_sender(&state, sender))
		return ;
	state.byte = (state.byte << 1) | (signum == SIGUSR2);
	state.bits++;
	ack = SIGUSR1;
	if (state.bits == 8 && process_byte(&state))
		ack = SIGUSR2;
	if (kill(sender, ack) == -1)
		reset_state(&state, 0);
}

int	main(void)
{
	struct sigaction	sa;

	sa.sa_sigaction = handle_signal;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	sigaddset(&sa.sa_mask, SIGUSR1);
	sigaddset(&sa.sa_mask, SIGUSR2);
	if (sigaction(SIGUSR1, &sa, NULL) == -1
		|| sigaction(SIGUSR2, &sa, NULL) == -1)
		return (ft_error("Error: sigaction failed\n"));
	ft_putstr_fd("Server PID: ", 1);
	ft_putnbr_fd(getpid(), 1);
	ft_putstr_fd("\n", 1);
	while (1)
		pause();
	return (0);
}
