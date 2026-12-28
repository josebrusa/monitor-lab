#ifndef MPL_RECEIVER_H
#define MPL_RECEIVER_H

#include <stdint.h>

#include "mpl/rtp.h"

typedef struct {
    uint8_t payload_type;
    int have_session;
    uint32_t ssrc;
    uint16_t expected_sequence;
    uint32_t expected_timestamp;
    uint32_t received;
    uint32_t lost;
    uint32_t late;
    uint32_t duplicate;
    uint32_t invalid;
    uint32_t sessions;
} mpl_receiver;

void mpl_receiver_init(mpl_receiver *receiver, uint8_t payload_type);
int mpl_receiver_push(mpl_receiver *receiver, const uint8_t *packet, size_t packet_len,
                      int32_t *samples, mpl_rtp_header *header);

#endif
