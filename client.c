/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 10:41:55 by grhaddad          #+#    #+#             */
/*   Updated: 2025/09/16 11:41:57 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

t_status g_status;

static void	ack_handler(int sig)
{
	(void)sig;
	g_status.ack = 1;
	g_status.bits++;
	if (g_status.bits == 8)
	{
		g_status.chars++;
		g_status.bits = 0;
	}
}

static void	send_bit(int pid, int bit)
{
	if (bit)
		kill(pid, SIGUSR2);
	else
		kill(pid, SIGUSR1);
	while (!g_status.ack)
		pause();
	g_status.ack = 0;
}

static void	send_message(int pid, char *str)
{
	unsigned char	c;
	int				i;

	while (*str)
	{
		c = *str++;
		i = 8;
		while (i--)
			send_bit(pid, (c >> i) & 1);
	}
	c = 0;
	i = 8;
	while (i--)
		send_bit(pid, 0);
}

int	main(int ac, char **av)
{
	int server_pid;

	if (ac != 3)
		return (1);
	server_pid = ft_atoi(av[1]);
	signal(SIGUSR1, ack_handler);
	g_status.ack = 0;
	g_status.bits = 0;
	g_status.chars = 0;
	ft_putstr_fd("Sent : ", 1);
	ft_putnbr_fd(ft_strlen(av[2]), 1);
	ft_putchar_fd('\n', 1);
	send_message(server_pid, av[2]);
	ft_putstr_fd("Received : ", 1);
	ft_putnbr_fd(g_status.chars, 1);
	ft_putchar_fd('\n', 1);
	return (0);
}
