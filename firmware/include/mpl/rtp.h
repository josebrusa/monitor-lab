#ifndef MPL_RTP_H
#define MPL_RTP_H

#include <stddef.h>
#include <stdint.h>

#define MPL_SAMPLE_RATE 48000
#define MPL_CHANNELS 16
#define MPL_SAMPLES_PER_PACKET 24
#define MPL_BYTES_PER_SAMPLE 3
#define MPL_RTP_HEADER_BYTES 12
#define MPL_PCM_BYTES (MPL_CHANNELS * MPL_SAMPLES_PER_PACKET * MPL_BYTES_PER_SAMPLE)
#define MPL_RTP_PACKET_BYTES (MPL_RTP_HEADER_BYTES + MPL_PCM_BYTES)
#define MPL_PACKET_RATE 2000

typedef struct {
    uint8_t payload_type;
    uint16_t sequence;
    uint32_t timestamp;
    uint32_t ssrc;
} mpl_rtp_header;

size_t mpl_rtp_pack(uint8_t *out, size_t out_len, const mpl_rtp_header *header,
                    const int32_t *samples);
int mpl_rtp_unpack(const uint8_t *packet, size_t packet_len, uint8_t expected_pt,
                   mpl_rtp_header *header, int32_t *samples);

#endif
