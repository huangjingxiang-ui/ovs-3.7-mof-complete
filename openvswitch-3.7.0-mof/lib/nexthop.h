#include "openvswitch/types.h"
#include "packets.h"
#include <errno.h>

#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <net/if.h>
#include <sys/socket.h>

#include "flow.h"
#include "netdev.h"
#include "packets.h"
#include "util.h"

#define NEXTHOP_HASH_SIZE 64

/* 下一跳/路由表项，以 port_name 为 key。 */
struct nexthop_entry {
    struct in6_addr port_ip;      /* 端口 IP */
    struct in6_addr nexthop_ip;   /* 下一跳 IP（全零表示直连/交换机模式） */
    char port_name[32];
    long long timestamp;
    struct nexthop_entry *next;
};

struct nexthop_table {
    struct nexthop_entry *buckets[NEXTHOP_HASH_SIZE];
};
static struct ovs_mutex nexthop_table_mutex = OVS_MUTEX_INITIALIZER;

void bridge_nexthop_init(void);
void nexthop_table_init(struct nexthop_table *tbl);
struct nexthop_entry *nexthop_lookup(const char *port_name);
void route_insert(struct nexthop_entry *nexthop_entry);


