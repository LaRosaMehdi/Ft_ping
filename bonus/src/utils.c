#include "../include/ft_ping.h"

void print_usage(void)
{
	printf("Usage: ft_ping [OPTION...] HOST ...\n");
	printf("Send ICMP ECHO_REQUEST packets to network hosts.\n\n");
	printf("  -v, --verbose           verbose output\n");
	printf("  -c, --count=NUMBER      stop after sending NUMBER packets\n");
	printf("  -i, --interval=SECONDS  wait SECONDS between sending each packet\n");
	printf("  -t, --ttl=NUMBER        set the IP Time To Live\n");
	printf("  -s, --size=NUMBER       use NUMBER as the number of data bytes\n");
	printf("  -W, --timeout=SECONDS   time to wait for response (in seconds)\n");
	printf("  -?, -h, --help         give this help list\n\n");
}

static int parse_number(const char *str, int *value, int min, int max, const char *option)
{
	long num;
	char *endptr;

	if (!str || *str == '\0')
	{
		fprintf(stderr, "ft_ping: option requires an argument -- '%s'\n", option);
		return (1);
	}

	num = strtol(str, &endptr, 10);
	if (*endptr != '\0' || num < min || num > max)
	{
		fprintf(stderr, "ft_ping: invalid argument: '%s' for option '%s'\n", str, option);
		return (1);
	}

	*value = (int)num;
	return (0);
}

static int parse_double(const char *str, double *value, double min, double max, const char *option)
{
	double num;
	char *endptr;

	if (!str || *str == '\0')
	{
		fprintf(stderr, "ft_ping: option requires an argument -- '%s'\n", option);
		return (1);
	}

	num = strtod(str, &endptr);
	if (*endptr != '\0' || num < min || num > max)
	{
		fprintf(stderr, "ft_ping: invalid argument: '%s' for option '%s'\n", str, option);
		return (1);
	}

	*value = num;
	return (0);
}

int parse_args(int argc, char **argv, t_ping *ping)
{
	int i;
	char *arg_value;

	if (argc < 2)
	{
		print_usage();
		return (1);
	}

	ping->verbose = 0;
	ping->target = NULL;
	ping->count = 0;
	ping->interval = DEFAULT_INTERVAL;
	ping->ttl = DEFAULT_TTL;
	ping->packet_size = PACKET_SIZE;
	ping->timeout = TIMEOUT_SEC;

	for (i = 1; i < argc; i++)
	{
		if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0)
		{
			ping->verbose = 1;
		}
		else if (strncmp(argv[i], "-c", 2) == 0 || strncmp(argv[i], "--count=", 8) == 0)
		{
			if (strncmp(argv[i], "--count=", 8) == 0)
				arg_value = argv[i] + 8;
			else if (strlen(argv[i]) > 2 && argv[i][2] != '\0')
				arg_value = argv[i] + 2;
			else if (i + 1 < argc)
				arg_value = argv[++i];
			else
				arg_value = NULL;

			if (parse_number(arg_value, &ping->count, 1, INT_MAX, "c") != 0)
				return (1);
		}
		else if (strncmp(argv[i], "-i", 2) == 0 || strncmp(argv[i], "--interval=", 11) == 0)
		{
			if (strncmp(argv[i], "--interval=", 11) == 0)
				arg_value = argv[i] + 11;
			else if (strlen(argv[i]) > 2 && argv[i][2] != '\0')
				arg_value = argv[i] + 2;
			else if (i + 1 < argc)
				arg_value = argv[++i];
			else
				arg_value = NULL;

			if (parse_double(arg_value, &ping->interval, 0.0, 3600.0, "i") != 0)
				return (1);
		}
		else if (strncmp(argv[i], "-t", 2) == 0 || strncmp(argv[i], "--ttl=", 6) == 0)
		{
			if (strncmp(argv[i], "--ttl=", 6) == 0)
				arg_value = argv[i] + 6;
			else if (strlen(argv[i]) > 2 && argv[i][2] != '\0')
				arg_value = argv[i] + 2;
			else if (i + 1 < argc)
				arg_value = argv[++i];
			else
				arg_value = NULL;

			if (parse_number(arg_value, &ping->ttl, 1, 255, "t") != 0)
				return (1);
		}
		else if (strncmp(argv[i], "-s", 2) == 0 || strncmp(argv[i], "--size=", 7) == 0)
		{
			if (strncmp(argv[i], "--size=", 7) == 0)
				arg_value = argv[i] + 7;
			else if (strlen(argv[i]) > 2 && argv[i][2] != '\0')
				arg_value = argv[i] + 2;
			else if (i + 1 < argc)
				arg_value = argv[++i];
			else
				arg_value = NULL;

			if (parse_number(arg_value, &ping->packet_size, MIN_PACKET_SIZE, MAX_PACKET_SIZE, "s") != 0)
				return (1);
		}
		else if (strncmp(argv[i], "-W", 2) == 0 || strncmp(argv[i], "--timeout=", 10) == 0)
		{
			if (strncmp(argv[i], "--timeout=", 10) == 0)
				arg_value = argv[i] + 10;
			else if (strlen(argv[i]) > 2 && argv[i][2] != '\0')
				arg_value = argv[i] + 2;
			else if (i + 1 < argc)
				arg_value = argv[++i];
			else
				arg_value = NULL;

			if (parse_number(arg_value, &ping->timeout, 1, 3600, "W") != 0)
				return (1);
		}
		else if (strcmp(argv[i], "-?") == 0 || strcmp(argv[i], "-h") == 0 
			|| strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-help") == 0)
		{
			print_usage();
			return (1);
		}
		else if (argv[i][0] == '-')
		{
			fprintf(stderr, "ft_ping: invalid option -- '%c'\n", argv[i][1]);
			print_usage();
			return (1);
		}
		else
		{
			if (ping->target == NULL)
				ping->target = argv[i];
			else
			{
				fprintf(stderr, "ft_ping: too many arguments\n");
				return (1);
			}
		}
	}

	if (ping->target == NULL)
	{
		fprintf(stderr, "ft_ping: missing host operand\n");
		print_usage();
		return (1);
	}

	return (0);
}

int resolve_hostname(const char *hostname, char *ip_str)
{
	struct addrinfo hints;
	struct addrinfo *result;
	struct sockaddr_in *addr_in;
	int ret;

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;

	ret = getaddrinfo(hostname, NULL, &hints, &result);
	if (ret != 0)
		return (1);

	addr_in = (struct sockaddr_in *)result->ai_addr;
	if (inet_ntop(AF_INET, &addr_in->sin_addr, ip_str, INET_ADDRSTRLEN) == NULL)
	{
		freeaddrinfo(result);
		return (1);
	}

	freeaddrinfo(result);
	return (0);
}

int setup_socket(t_ping *ping)
{
	int sockfd;

	sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
	if (sockfd < 0)
	{
		if (errno == EPERM)
		{
			fprintf(stderr, "ft_ping: socket: Operation not permitted\n");
			fprintf(stderr, "ft_ping: You must run as root or with appropriate privileges\n");
		}
		else
		{
			perror("ft_ping: socket");
		}
		return (-1);
	}

	if (setsockopt(sockfd, IPPROTO_IP, IP_TTL, &ping->ttl, sizeof(ping->ttl)) < 0)
	{
		perror("ft_ping: setsockopt IP_TTL");
		close(sockfd);
		return (-1);
	}

	return (sockfd);
}

int init_ping(t_ping *ping)
{
	char ip_str[INET_ADDRSTRLEN];
	struct in_addr addr;

	if (inet_pton(AF_INET, ping->target, &addr) == 1)
	{
		if (inet_ntop(AF_INET, &addr, ip_str, INET_ADDRSTRLEN) == NULL)
		{
			fprintf(stderr, "ft_ping: invalid address\n");
			return (1);
		}
	}
	else
	{
		if (resolve_hostname(ping->target, ip_str) != 0)
		{
			fprintf(stderr, "ft_ping: unknown host %s\n", ping->target);
			return (1);
		}
	}

	ping->ip_str = (char *)malloc(INET_ADDRSTRLEN);
	if (!ping->ip_str)
	{
		perror("ft_ping: malloc");
		return (1);
	}
	strncpy(ping->ip_str, ip_str, INET_ADDRSTRLEN);
	ping->ip_str[INET_ADDRSTRLEN - 1] = '\0';

	memset(&ping->dest_addr, 0, sizeof(ping->dest_addr));
	ping->dest_addr.sin_family = AF_INET;
	if (inet_pton(AF_INET, ip_str, &ping->dest_addr.sin_addr) != 1)
	{
		fprintf(stderr, "ft_ping: invalid address\n");
		free(ping->ip_str);
		return (1);
	}

	ping->sockfd = setup_socket(ping);
	if (ping->sockfd < 0)
	{
		free(ping->ip_str);
		return (1);
	}

	return (0);
}

void setup_signal_handlers(t_ping *ping)
{
	(void)ping;
	signal(SIGINT, signal_handler);
}

unsigned short checksum(void *b, int len)
{
	unsigned short *buf = b;
	unsigned int sum = 0;
	unsigned short result;

	while (len > 1)
	{
		sum += *buf++;
		len -= 2;
	}

	if (len == 1)
		sum += *(unsigned char *)buf << 8;

	while (sum >> 16)
		sum = (sum & 0xFFFF) + (sum >> 16);

	result = ~sum;
	return (result);
}

int send_packet(t_ping *ping)
{
	char *packet;
	struct icmphdr *icmp;
	int ret;
	int packet_len = ping->packet_size;

	packet = (char *)malloc(packet_len);
	if (!packet)
	{
		perror("ft_ping: malloc");
		return (1);
	}

	memset(packet, 0, packet_len);

	icmp = (struct icmphdr *)packet;
	icmp->type = ICMP_ECHO;
	icmp->code = 0;
	icmp->un.echo.id = htons(ping->pid);
	icmp->un.echo.sequence = htons(ping->sequence);
	icmp->checksum = 0;
	icmp->checksum = checksum(packet, packet_len);

	ret = sendto(ping->sockfd, packet, packet_len, 0,
		(struct sockaddr *)&ping->dest_addr, sizeof(ping->dest_addr));

	free(packet);

	if (ret < 0)
	{
		if (ping->verbose)
			perror("ft_ping: sendto");
		return (1);
	}

	ping->packets_sent++;
	return (0);
}

int receive_packet(t_ping *ping, int *ttl)
{
	char buffer[65535];
	struct iphdr *ip;
	struct icmphdr *icmp;
	struct sockaddr_in from;
	socklen_t fromlen = sizeof(from);
	int ret;
	fd_set readfds;
	struct timeval timeout;
	int ip_header_len;

	FD_ZERO(&readfds);
	FD_SET(ping->sockfd, &readfds);
	timeout.tv_sec = ping->timeout;
	timeout.tv_usec = 0;

	ret = select(ping->sockfd + 1, &readfds, NULL, NULL, &timeout);
	if (ret <= 0)
	{
		return (1);
	}

	ret = recvfrom(ping->sockfd, buffer, sizeof(buffer), 0,
		(struct sockaddr *)&from, &fromlen);

	if (ret < 0)
	{
		if (ping->verbose)
			perror("ft_ping: recvfrom");
		return (1);
	}

	if (ret < (int)sizeof(struct iphdr))
		return (1);

	ip = (struct iphdr *)buffer;
	if (ip->protocol != IPPROTO_ICMP)
		return (1);

	if (ttl)
		*ttl = ip->ttl;

	ip_header_len = ip->ihl * 4;
	if (ret < ip_header_len + (int)sizeof(struct icmphdr))
		return (1);

	icmp = (struct icmphdr *)(buffer + ip_header_len);

	if (icmp->type == ICMP_ECHOREPLY)
	{
		if (ntohs(icmp->un.echo.id) == ping->pid &&
			ntohs(icmp->un.echo.sequence) == ping->sequence)
		{
			return (0);
		}
	}
	else if (ping->verbose)
	{
		char from_ip[INET_ADDRSTRLEN];
		inet_ntop(AF_INET, &from.sin_addr, from_ip, INET_ADDRSTRLEN);
		if (icmp->type == ICMP_TIME_EXCEEDED)
			fprintf(stderr, "From %s icmp_seq=%d Time to live exceeded\n",
				from_ip, ping->sequence);
		else if (icmp->type == ICMP_DEST_UNREACH)
			fprintf(stderr, "From %s icmp_seq=%d Destination unreachable\n",
				from_ip, ping->sequence);
	}

	return (1);
}

void display_ping_header(t_ping *ping)
{
	printf("PING %s (%s) %d(%d) bytes of data.\n",
		ping->target, ping->ip_str,
		ping->packet_size - ICMP_HEADER_SIZE,
		ping->packet_size + IP_HEADER_SIZE);
}

int process_ping_cycle(t_ping *ping)
{
	struct timeval start_time, end_time;
	double rtt;
	int ttl = ping->ttl;

	if (send_packet(ping) != 0)
	{
		if (ping->verbose)
			fprintf(stderr, "ft_ping: send packet failed\n");
		return (1);
	}

	gettimeofday(&start_time, NULL);
	if (receive_packet(ping, &ttl) == 0)
	{
		gettimeofday(&end_time, NULL);
		rtt = get_time_ms(&start_time, &end_time);
		
		update_statistics(ping, rtt);
		
		display_ping_result(ping, ttl, rtt);
		
		return (0);
	}
	else
	{
		return (1);
	}
}

void update_statistics(t_ping *ping, double rtt)
{
	ping->packets_received++;
	ping->total_time += rtt;
	
	if (ping->min_time < 0 || rtt < ping->min_time)
		ping->min_time = rtt;
	if (ping->max_time < 0 || rtt > ping->max_time)
		ping->max_time = rtt;
}

void display_ping_result(t_ping *ping, int ttl, double rtt)
{
	printf("%d bytes from %s: icmp_seq=%d ttl=%d time=%.3f ms\n",
		ping->packet_size - ICMP_HEADER_SIZE,
		ping->ip_str,
		ping->sequence,
		ttl,
		rtt);
}

void wait_between_pings(t_ping *ping)
{
	unsigned long usec = (unsigned long)(ping->interval * 1000000.0);
	usleep(usec);
}

void ping_loop(t_ping *ping)
{
	display_ping_header(ping);

	while (ping->count == 0 || ping->packets_sent < ping->count)
	{
		process_ping_cycle(ping);
		
		if (ping->count > 0 && ping->packets_sent >= ping->count)
			break;
		
		ping->sequence++;
		
		wait_between_pings(ping);
	}

	print_statistics(ping);
	cleanup_ping(ping);
	exit(0);
}

double get_time_ms(struct timeval *start, struct timeval *end)
{
	double start_ms = start->tv_sec * 1000.0 + start->tv_usec / 1000.0;
	double end_ms = end->tv_sec * 1000.0 + end->tv_usec / 1000.0;
	return (end_ms - start_ms);
}

void print_statistics(t_ping *ping)
{
	double packet_loss;
	double avg_time;

	printf("\n--- %s ping statistics ---\n", ping->target);
	printf("%d packets transmitted, %d received",
		ping->packets_sent, ping->packets_received);

	if (ping->packets_sent > 0)
	{
		packet_loss = ((double)(ping->packets_sent - ping->packets_received)
			/ ping->packets_sent) * 100.0;
		printf(", %.0f%% packet loss", packet_loss);
	}

	printf("\n");

	if (ping->packets_received > 0)
	{
		avg_time = ping->total_time / ping->packets_received;
		printf("rtt min/avg/max = %.3f/%.3f/%.3f ms\n",
			ping->min_time, avg_time, ping->max_time);
	}
}

void cleanup_ping(t_ping *ping)
{
	if (ping->sockfd >= 0)
		close(ping->sockfd);
	if (ping->ip_str)
		free(ping->ip_str);
}
