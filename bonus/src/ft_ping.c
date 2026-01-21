#include "../include/ft_ping.h"

t_ping *g_ping = NULL;

void signal_handler(int sig)
{
	(void)sig;
	if (g_ping)
	{
		print_statistics(g_ping);
		cleanup_ping(g_ping);
		exit(0);
	}
}

int main(int argc, char **argv)
{
	t_ping ping;

	memset(&ping, 0, sizeof(t_ping));
	ping.sequence = 0;
	ping.packets_sent = 0;
	ping.packets_received = 0;
	ping.min_time = -1;
	ping.max_time = -1;
	ping.total_time = 0;
	ping.pid = getpid();
	ping.sockfd = -1;
	ping.count = 0;
	ping.interval = DEFAULT_INTERVAL;
	ping.ttl = DEFAULT_TTL;
	ping.packet_size = PACKET_SIZE;
	ping.timeout = TIMEOUT_SEC;
	g_ping = &ping;

	if (parse_args(argc, argv, &ping) != 0)
		return (1);

	if (init_ping(&ping) != 0)
		return (1);

	setup_signal_handlers(&ping);

	ping_loop(&ping);

	cleanup_ping(&ping);
	return (0);
}
