#include "mpl/receiver.h"

void mpl_receiver_init(mpl_receiver *receiver, uint8_t payload_type)
{
    if (receiver == NULL) {
        return;
    }
    receiver->payload_type = payload_type;
    receiver->have_session = 0;
    receiver->ssrc = 0;
    receiver->expected_sequence = 0;
    receiver->expected_timestamp = 0;
    receiver->received = 0;
    receiver->lost = 0;
    receiver->late = 0;
    receiver->duplicate = 0;
    receiver->invalid = 0;
    receiver->sessions = 0;
}

int mpl_receiver_push(mpl_receiver *receiver, const uint8_t *packet, size_t packet_len,
                      int32_t *samples, mpl_rtp_header *header)
{
    uint16_t delta;

    if (receiver == NULL || mpl_rtp_unpack(packet, packet_len, receiver->payload_type, header, samples) != 0) {
        if (receiver != NULL) {
            receiver->invalid++;
        }
        return -1;
    }

    if (!receiver->have_session || header->ssrc != receiver->ssrc) {
        receiver->have_session = 1;
        receiver->ssrc = header->ssrc;
        receiver->expected_sequence = (uint16_t)(header->sequence + 1);
        receiver->expected_timestamp = header->timestamp + MPL_SAMPLES_PER_PACKET;
        receiver->sessions++;
        receiver->received++;
        return 1;
    }

    delta = (uint16_t)(header->sequence - receiver->expected_sequence);
    if (header->sequence == (uint16_t)(receiver->expected_sequence - 1)) {
        receiver->duplicate++;
        return 0;
    }
    if (delta > 0x8000u) {
        receiver->late++;
        return 0;
    }
    if (delta > 0) {
        receiver->lost += delta;
    }
    if (header->timestamp != receiver->expected_timestamp + (uint32_t)delta * MPL_SAMPLES_PER_PACKET) {
        receiver->invalid++;
        return -1;
    }

    receiver->expected_sequence = (uint16_t)(header->sequence + 1);
    receiver->expected_timestamp = header->timestamp + MPL_SAMPLES_PER_PACKET;
    receiver->received++;
    return 1;
}
