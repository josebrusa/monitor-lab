#include "mpl/jitter.h"
#include "mpl/mixer.h"
#include "mpl/receiver.h"

#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    const char *group;
    int port;
    int payload_type;
    int packets;
    int fd;
    struct sockaddr_in addr;
    struct ip_mreq membership;
    mpl_receiver receiver;
    mpl_jitter jitter;
    mpl_mixer mixer;
    int received = 0;

    if (argc != 5) {
        fprintf(stderr, "usage: mpl-receiver group port payload_type packets\n");
        return 2;
    }

    group = argv[1];
    port = atoi(argv[2]);
    payload_type = atoi(argv[3]);
    packets = atoi(argv[4]);

    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("socket");
        return 1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons((uint16_t)port);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(fd);
        return 1;
    }

    memset(&membership, 0, sizeof(membership));
    if (inet_pton(AF_INET, group, &membership.imr_multiaddr) != 1) {
        fprintf(stderr, "invalid group\n");
        close(fd);
        return 2;
    }
    membership.imr_interface.s_addr = htonl(INADDR_LOOPBACK);
    if (setsockopt(fd, IPPROTO_IP, IP_ADD_MEMBERSHIP, &membership, sizeof(membership)) < 0) {
        perror("membership");
        close(fd);
        return 1;
    }

    {
        struct timeval timeout;
        timeout.tv_sec = 2;
        timeout.tv_usec = 0;
        if (setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
            perror("timeout");
            close(fd);
            return 1;
        }
    }

    mpl_receiver_init(&receiver, (uint8_t)payload_type);
    mpl_jitter_init(&jitter);
    mpl_mixer_init(&mixer);
    mpl_mixer_set(&mixer, 0, 1.0f, -1.0f);

    while (packets <= 0 || received < packets) {
        uint8_t packet[2048];
        int32_t samples[MPL_CHANNELS * MPL_SAMPLES_PER_PACKET];
        int32_t ordered[MPL_CHANNELS * MPL_SAMPLES_PER_PACKET];
        float left[MPL_SAMPLES_PER_PACKET];
        float right[MPL_SAMPLES_PER_PACKET];
        mpl_rtp_header header;
        uint32_t timestamp = 0;
        ssize_t n = recv(fd, packet, sizeof(packet), 0);
        int accepted;

        if (n < 0) {
            perror("recv");
            close(fd);
            return 1;
        }

        accepted = mpl_receiver_push(&receiver, packet, (size_t)n, samples, &header);
        if (accepted <= 0) {
            continue;
        }
        if (mpl_jitter_push(&jitter, header.sequence, header.timestamp, samples) < 0) {
            continue;
        }
        if (mpl_jitter_pop(&jitter, ordered, &timestamp) == 1) {
            mpl_mixer_process(&mixer, ordered, left, right, MPL_SAMPLES_PER_PACKET);
            mpl_limiter_process(left, right, MPL_SAMPLES_PER_PACKET, 0.5f);
        }
        received++;
    }

    printf("received=%u lost=%u late=%u duplicate=%u invalid=%u sessions=%u underrun=%u overflow=%u\n",
           receiver.received, receiver.lost, receiver.late, receiver.duplicate, receiver.invalid,
           receiver.sessions, jitter.underrun, jitter.overflow);
    close(fd);
    return receiver.invalid == 0 ? 0 : 1;
}
