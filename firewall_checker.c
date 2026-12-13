#include <stdio.h>
#include <string.h>

typedef struct {
    char src_ip[32];
    int port;
    char proto[8];
    char action[8]; /* ALLOW veya DROP */
} Rule;

int main(void) {
    Rule rules[] = {
        {"192.168.1.10", 22,   "TCP",  "ALLOW"},
        {"0.0.0.0",      22,   "TCP",  "DROP"},
        {"0.0.0.0",      23,   "TCP",  "DROP"},
        {"0.0.0.0",      80,   "TCP",  "ALLOW"},
        {"0.0.0.0",      443,  "TCP",  "ALLOW"},
        {"0.0.0.0",      53,   "UDP",  "ALLOW"}
    };
    int rule_count = sizeof(rules) / sizeof(rules[0]);

    char pkt_ip[32];
    int pkt_port;
    char pkt_proto[8];

    printf("Kaynak IP girin (orn. 192.168.1.50): ");
    if (scanf("%31s", pkt_ip) != 1) return 1;

    printf("Hedef Port girin (orn. 22): ");
    if (scanf("%d", &pkt_port) != 1) return 1;

    printf("Protokol girin (TCP / UDP): ");
    if (scanf("%7s", pkt_proto) != 1) return 1;

    const char *decision = "DROP"; /* Varsayilan: izin verilmeyenleri reddet */
    int matched_rule = -1;

    for (int i = 0; i < rule_count; i++) {
        int ip_match = (strcmp(rules[i].src_ip, "0.0.0.0") == 0) ||
                       (strcmp(rules[i].src_ip, pkt_ip) == 0);
        int port_match = (rules[i].port == pkt_port);
        int proto_match = (strcmp(rules[i].proto, pkt_proto) == 0);

        if (ip_match && port_match && proto_match) {
            decision = rules[i].action;
            matched_rule = i + 1;
            break;
        }
    }

    printf("\n--- Paket Karari ---\n");
    printf("Paket : %s -> Port %d (%s)\n", pkt_ip, pkt_port, pkt_proto);
    if (matched_rule != -1) {
        printf("Eslesen Kural: #%d\n", matched_rule);
    } else {
        printf("Eslesen Kural: Yok (Varsayilan politika uygulandi)\n");
    }
    printf("Sonuc : %s\n", decision);

    return 0;
}
