#include "mpl/rtp.h"

static void write_be16(uint8_t *p, uint16_t value)
{
    p[0] = (uint8_t)(value >> 8);
    p[1] = (uint8_t)value;
}

static void write_be32(uint8_t *p, uint32_t value)
{
    p[0] = (uint8_t)(value >> 24);
    p[1] = (uint8_t)(value >> 16);
    p[2] = (uint8_t)(value >> 8);
    p[3] = (uint8_t)value;
}

static uint16_t read_be16(const uint8_t *p)
{
    return (uint16_t)((p[0] << 8) | p[1]);
}

static uint32_t read_be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static void write_l24(uint8_t *p, int32_t sample)
{
    uint32_t value = (uint32_t)sample & 0x00FFFFFFu;
    p[0] = (uint8_t)(value >> 16);
    p[1] = (uint8_t)(value >> 8);
    p[2] = (uint8_t)value;
}

static int32_t read_l24(const uint8_t *p)
{
    int32_t value = (int32_t)(((uint32_t)p[0] << 16) | ((uint32_t)p[1] << 8) | p[2]);
    if (value & 0x00800000) {
        value |= ~0x00FFFFFF;
    }
    return value;
}

size_t mpl_rtp_pack(uint8_t *out, size_t out_len, const mpl_rtp_header *header,
                    const int32_t *samples)
{
    size_t i;

    if (out == NULL || header == NULL || samples == NULL || out_len < MPL_RTP_PACKET_BYTES) {
        return 0;
    }

    out[0] = 0x80;
    out[1] = (uint8_t)(header->payload_type & 0x7F);
    write_be16(out + 2, header->sequence);
    write_be32(out + 4, header->timestamp);
    write_be32(out + 8, header->ssrc);

    for (i = 0; i < (size_t)MPL_CHANNELS * MPL_SAMPLES_PER_PACKET; i++) {
        write_l24(out + MPL_RTP_HEADER_BYTES + i * MPL_BYTES_PER_SAMPLE, samples[i]);
    }

    return MPL_RTP_PACKET_BYTES;
}

int mpl_rtp_unpack(const uint8_t *packet, size_t packet_len, uint8_t expected_pt,
                   mpl_rtp_header *header, int32_t *samples)
{
    size_t i;

    if (packet == NULL || header == NULL || samples == NULL) {
        return -1;
    }
    if (packet_len != MPL_RTP_PACKET_BYTES) {
        return -1;
    }
    if ((packet[0] & 0xC0) != 0x80 || (packet[0] & 0x20) != 0 || (packet[0] & 0x0F) != 0) {
        return -1;
    }
    if ((packet[1] & 0x7F) != (expected_pt & 0x7F)) {
        return -1;
    }

    header->payload_type = (uint8_t)(packet[1] & 0x7F);
    header->sequence = read_be16(packet + 2);
    header->timestamp = read_be32(packet + 4);
    header->ssrc = read_be32(packet + 8);

    for (i = 0; i < (size_t)MPL_CHANNELS * MPL_SAMPLES_PER_PACKET; i++) {
        samples[i] = read_l24(packet + MPL_RTP_HEADER_BYTES + i * MPL_BYTES_PER_SAMPLE);
    }

    return 0;
}
