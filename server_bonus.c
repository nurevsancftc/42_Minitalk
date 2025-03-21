/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/04 14:49:08 by nuciftci          #+#    #+#             */
/*   Updated: 2025/03/09 17:31:44 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

void	signal_handler(int sig, siginfo_t *info, void *context)
{
	static int	bit = 0;
	static char	c = 0;

	(void)context;
	if (sig == SIGUSR2)
		c |= (1 << bit);
	bit++;
	if (bit == 8)
	{
		if (c == '\0')
		{
			ft_putstr("\nTransmission complete. Sender PID: ");
			ft_putnbr(info->si_pid);
			write(1, "\n", 1);
		}
		else
			write(1, &c, 1);
		bit = 0;
		c = 0;
	}
	kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	received_signal;

	received_signal.sa_sigaction = signal_handler;
	received_signal.sa_flags = SA_SIGINFO;
	sigemptyset(&received_signal.sa_mask);
	if (sigaction(SIGUSR1, &received_signal, NULL) == -1)
	{
		ft_putstr("Error: Failed to set up SIGUSR1 handler.\n");
		return (1);
	}
	if (sigaction(SIGUSR2, &received_signal, NULL) == -1)
	{
		ft_putstr("Error: Failed to set up SIGUSR2 handler.\n");
		return (1);
	}
	write(1, "Server is running. PID: ", 24);
	ft_putnbr(getpid());
	ft_putstr("\nWaiting for incoming messages...\n");
	while (1)
		pause();
	return (0);
}
