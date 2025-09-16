/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 10:43:10 by grhaddad          #+#    #+#             */
/*   Updated: 2025/09/16 11:46:17 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

pid_t g_client_pid = 0;

static void	handle_signal(int sig, siginfo_t *info, void *ctx)
{
	static unsigned char	c = 0;
	static int				bits = 0;

	(void)ctx;
	if (!g_client_pid)
		g_client_pid = info->si_pid;
	if (info->si_pid != g_client_pid)
		return ;
	c <<= 1;
	if (sig == SIGUSR2)
		c |= 1;
	bits++;
	if (bits == 8)
	{
		if (c == 0)
		{
			write(1, "\n", 1);
			g_client_pid = 0;
		}
		else
			write(1, &c, 1);
		c = 0;
		bits = 0;
	}
	kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	sa;

	ft_putstr_fd("Server PID: ", 1);
	ft_putnbr_fd(getpid(), 1);
	ft_putchar_fd('\n', 1);
	sa.sa_sigaction = handle_signal;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
		pause();
	return (0);
}
