#ifndef FT_PING_H
# define FT_PING_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/socket.h>
# include <sys/time.h>
# include <netinet/in.h>
# include <netinet/ip.h>
# include <netinet/ip_icmp.h>
# include <arpa/inet.h>
# include <netdb.h>
# include <signal.h>
# include <errno.h>
# include <stdbool.h>
# include <limits.h>
# include <time.h>

# ifdef __APPLE__
struct iphdr {
	unsigned int	ihl:4;
	unsigned int	version:4;
	unsigned char	tos;
	unsigned short	tot_len;
	unsigned short	id;
	unsigned short	frag_off;
	unsigned char	ttl;
	unsigned char	protocol;
	unsigned short	check;
	unsigned int	saddr;
	unsigned int	daddr;
};

struct icmphdr {
	unsigned char	type;
	unsigned char	code;
	unsigned short	checksum;
	union {
		struct {
			unsigned short	id;
			unsigned short	sequence;
		} echo;
		unsigned int gateway;
		struct {
			unsigned short	unused;
			unsigned short	mtu;
		} frag;
	} un;
};

#  ifndef ICMP_ECHO
#   define ICMP_ECHO		8
#  endif
#  ifndef ICMP_ECHOREPLY
#   define ICMP_ECHOREPLY	0
#  endif
#  ifndef ICMP_TIME_EXCEEDED
#   define ICMP_TIME_EXCEEDED	11
#  endif
#  ifndef ICMP_DEST_UNREACH
#   define ICMP_DEST_UNREACH	3
#  endif
# endif

# define PACKET_SIZE 64
# define ICMP_HEADER_SIZE 8
# define IP_HEADER_SIZE 20
# define DEFAULT_TTL 64
# define TIMEOUT_SEC 1
# define DEFAULT_INTERVAL 1.0
# define MIN_PACKET_SIZE 28
# define MAX_PACKET_SIZE 65507

typedef struct s_ping
{
	char			*target;
	char			*ip_str;
	struct sockaddr_in	dest_addr;
	int			sockfd;
	int			verbose;
	int			sequence;
	int			packets_sent;
	int			packets_received;
	double			min_time;
	double			max_time;
	double			total_time;
	pid_t			pid;
	int			count;
	double			interval;
	int			ttl;
	int			packet_size;
	int			timeout;
}	t_ping;

extern t_ping	*g_ping;

int		parse_args(int argc, char **argv, t_ping *ping);
void		print_usage(void);

int		init_ping(t_ping *ping);
int		resolve_hostname(const char *hostname, char *ip_str);
int		setup_socket(t_ping *ping);
void		setup_signal_handlers(t_ping *ping);

unsigned short	checksum(void *b, int len);
int		send_packet(t_ping *ping);
int		receive_packet(t_ping *ping, int *ttl);

void		ping_loop(t_ping *ping);
void		display_ping_header(t_ping *ping);
int		process_ping_cycle(t_ping *ping);
void		update_statistics(t_ping *ping, double rtt);
void		display_ping_result(t_ping *ping, int ttl, double rtt);
void		wait_between_pings(t_ping *ping);

double		get_time_ms(struct timeval *start, struct timeval *end);
void		print_statistics(t_ping *ping);
void		cleanup_ping(t_ping *ping);

void		signal_handler(int sig);

#endif
