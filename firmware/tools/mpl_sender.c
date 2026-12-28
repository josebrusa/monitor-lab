#include "mpl/generator.h"
#include "mpl/rtp.h"

#include <arpa/inet.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>



static void sleep_packet(void)
{
    struct timespec delay;

    delay.tv_sec = 0;
    delay.tv_nsec = 500000;
    nanosleep(&delay, NULL);
}

int main(int argc, char **argv)
{
    const char *group;
    int port;
    int payload_type;
    int packets;
    int fd;
    struct sockaddr_in addr;
    mpl_rtp_header header;
    int32_t samples[MPL_CHANNELS * MPL_SAMPLES_PER_PACKET];
    uint8_t packet[MPL_RTP_PACKET_BYTES];
    int i;

    if (argc != 6) {
        fprintf(stderr, "usage: mpl-sender group port payload_type packets ssrc\n");
        return 2;
    }

    group = argv[1];
    port = atoi(argv[2]);
    payload_type = atoi(argv[3]);
    packets = atoi(argv[4]);
    header.ssrc = (uint32_t)strtoul(argv[5], NULL, 10);
    header.payload_type = (uint8_t)payload_type;
    header.sequence = 1;
    header.timestamp = 0;

    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("socket");
        return 1;
    }

    {
        unsigned char loop = 1;
        struct in_addr iface;
        iface.s_addr = htonl(INADDR_LOOPBACK);
        if (setsockopt(fd, IPPROTO_IP, IP_MULTICAST_IF, &iface, sizeof(iface)) < 0 ||
            setsockopt(fd, IPPROTO_IP, IP_MULTICAST_LOOP, &loop, sizeof(loop)) < 0) {
            perror("multicast");
            close(fd);
            return 1;
        }
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons((uint16_t)port);
    if (inet_pton(AF_INET, group, &addr.sin_addr) != 1) {
        fprintf(stderr, "invalid group\n");
        close(fd);
        return 2;
    }

    for (i = 0; packets <= 0 || i < packets; i++) {
        size_t packed;
        mpl_generator_fill(samples, header.timestamp, 200000);
        packed = mpl_rtp_pack(packet, sizeof(packet), &header, samples);
        if (packed != MPL_RTP_PACKET_BYTES) {
            fprintf(stderr, "pack failed\n");
            close(fd);
            return 1;
        }
        if (sendto(fd, packet, packed, 0, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
            perror("sendto");
            close(fd);
            return 1;
        }
        header.sequence = (uint16_t)(header.sequence + 1);
        header.timestamp += MPL_SAMPLES_PER_PACKET;
        sleep_packet();
    }

    close(fd);
    return 0;
}
