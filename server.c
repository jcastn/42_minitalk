/* MiniTalk Server */
#include "minitalk.h"

static t_dyntab	g_tab;

static void	alloc_dyntab(void)
{
	if (g_tab.size != 0)
		free(g_tab.data);
	g_tab.size = 64;
	g_tab.data = ft_calloc(g_tab.size, sizeof(char));
	g_tab.count = 0;
	g_tab.bit_count = 0;
	g_tab.byte = 0;
}

static void	signal_handler(int signum, siginfo_t *info, void *context)
{
	(void)context;
	g_tab.byte = (g_tab.byte << 1) | (signum == SIGUSR2);
	g_tab.bit_count++;
	if (info && info->si_pid > 0)
	{
		kill(info->si_pid, SIGUSR1);
	}
}

static void	init_server(void)
{
	struct sigaction	sa;

	sa.sa_sigaction = signal_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	alloc_dyntab();
}

int	main(void)
{
	ft_printf("MiniTalk Server (PID : %d)\n", getpid());
	init_server();
	while (1)
	{
		g_tab.byte = 0;
		g_tab.bit_count = 0;
		while (g_tab.bit_count < 8)
			pause();
		if (g_tab.count >= g_tab.size)
		{
			g_tab.data = ft_realloc(g_tab.data, g_tab.size, g_tab.size * 2);
			ft_printf("realloc on %d bytes\n", g_tab.size);
			if (!g_tab.data)
				return (1);
			g_tab.size *= 2;
		}
		g_tab.data[g_tab.count] = g_tab.byte;
		if (g_tab.data[g_tab.count] == '\0')
		{
			ft_printf("%s\n", g_tab.data);
			alloc_dyntab();
		}
		else
			g_tab.count++;
	}
}
