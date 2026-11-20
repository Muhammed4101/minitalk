/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_utf8_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muharsla <muharsla@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 11:30:38 by muharsla          #+#    #+#             */
/*   Updated: 2026/12/10 19:50:43 by muharsla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

static int	utf8_sequence_len(unsigned char byte)
{
	if (byte < 0x80)
		return (1);
	if ((byte & 0xE0) == 0xC0)
		return (2);
	if ((byte & 0xF0) == 0xE0)
		return (3);
	if ((byte & 0xF8) == 0xF0)
		return (4);
	return (1);
}

void	utf8_flush(t_server *state)
{
	if (state->utf8_len > 0)
		write(1, state->utf8, state->utf8_len);
	state->utf8_len = 0;
	state->utf8_need = 0;
}

void	utf8_push(t_server *state, unsigned char byte)
{
	if (state->utf8_len > 0 && (byte & 0xC0) != 0x80)
		utf8_flush(state);
	if (state->utf8_len == 0)
		state->utf8_need = utf8_sequence_len(byte);
	state->utf8[state->utf8_len] = byte;
	state->utf8_len++;
	if (state->utf8_len == state->utf8_need)
		utf8_flush(state);
}
