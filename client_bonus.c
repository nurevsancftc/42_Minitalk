/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/09 17:10:13 by nuciftci          #+#    #+#             */
/*   Updated: 2025/03/09 17:31:18 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

volatile sig_atomic_t	g_flag = 0;

void	set_flag(int sig)
{
	(void)sig;
	if (sig == SIGUSR1)
		g_flag = 1;
}

void	send_signal(int server_pid, char c)
{
	int	bit;

	bit = 0;
	while (bit < 8)
	{
		if (c & (1 << bit))
			kill(server_pid, SIGUSR2);
		else
			kill(server_pid, SIGUSR1);
		while (!g_flag)
			;
		g_flag = 0;
		bit++;
	}
}

int	main(int argc, char *argv[])
{
	int		server_pid;
	char	*message;

	if (argc != 3)
	{
		ft_putstr("Error: Incorrect number of arguments.\n");
		ft_putstr("Usage: ./client <PID> <message>\n");
		return (1);
	}
	server_pid = ft_atoi(argv[1]);
	if (kill(server_pid, 0) == -1 || server_pid <= 0)
	{
		ft_putstr("Error: Invalid or unreachable PID.\n");
		return (1);
	}
	signal(SIGUSR1, set_flag);
	message = argv[2];
	while (*message)
		send_signal(server_pid, *message++);
	send_signal(server_pid, '\0');
	return (0);
}
