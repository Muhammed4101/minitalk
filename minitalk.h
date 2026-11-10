/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muharsla <muharsla@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 11:30:13 by muharsla          #+#    #+#             */
/*   Updated: 2026/12/10 19:41:50 by muharsla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# include <signal.h>
# include <unistd.h>

# define ACK_POLL_US 100  
# define ACK_TIMEOUT 50000

typedef struct s_server
{
	pid_t			client;
	unsigned char	byte;
	int				bits;
}	t_server;

size_t	ft_strlen(const char *str);
void	ft_putstr_fd(const char *str, int fd);
void	ft_putnbr_fd(long nbr, int fd);
pid_t	ft_parse_pid(const char *str);
int		ft_error(const char *msg);

#endif
