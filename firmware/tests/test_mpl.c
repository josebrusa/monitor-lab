#include "mpl/generator.h"
#include "mpl/jitter.h"
#include "mpl/mixer.h"
#include "mpl/receiver.h"
#include "mpl/rtp.h"

#include <stdio.h>
#include <string.h>

static int failures;

static void expect(int condition, const char *name)
{
    if (!condition) {
        fprintf(stderr, "FAIL %s\n", name);
        failures++;
    }
}

int main(void)
{
    int32_t samples[MPL_CHANNELS * MPL_SAMPLES_PER_PACKET];
    int32_t decoded[MPL_CHANNELS * MPL_SAMPLES_PER_PACKET];
    uint8_t packet[MPL_RTP_PACKET_BYTES];
    mpl_rtp_header header;
    mpl_rtp_header parsed;
    mpl_receiver receiver;
    mpl_jitter jitter;
    mpl_mixer mixer;
    float left[MPL_SAMPLES_PER_PACKET];
    float right[MPL_SAMPLES_PER_PACKET];
    uint32_t timestamp = 0;
    size_t packed;

    header.payload_type = 96;
    header.sequence = 10;
    header.timestamp = 1000;
    header.ssrc = 42;
    mpl_generator_fill(samples, 0, 1000);
    packed = mpl_rtp_pack(packet, sizeof(packet), &header, samples);
    expect(packed == MPL_RTP_PACKET_BYTES, "packet size");
    expect(MPL_PCM_BYTES == 1152, "pcm bytes");
    expect(mpl_rtp_unpack(packet, packed, 96, &parsed, decoded) == 0, "unpack");
    expect(parsed.sequence == 10 && parsed.timestamp == 1000 && parsed.ssrc == 42, "header");
    expect(memcmp(samples, decoded, sizeof(samples)) == 0, "samples");

    mpl_receiver_init(&receiver, 96);
    expect(mpl_receiver_push(&receiver, packet, packed, decoded, &parsed) == 1, "first");
    header.sequence = 12;
    header.timestamp = 1000 + 2 * MPL_SAMPLES_PER_PACKET;
    packed = mpl_rtp_pack(packet, sizeof(packet), &header, samples);
    expect(mpl_receiver_push(&receiver, packet, packed, decoded, &parsed) == 1, "gap");
    expect(receiver.lost == 1, "lost count");

    header.sequence = 11;
    header.timestamp = 1000 + MPL_SAMPLES_PER_PACKET;
    packed = mpl_rtp_pack(packet, sizeof(packet), &header, samples);
    expect(mpl_receiver_push(&receiver, packet, packed, decoded, &parsed) == 0, "late");
    expect(receiver.late == 1, "late count");

    header.ssrc = 99;
    header.sequence = 1;
    header.timestamp = 0;
    packed = mpl_rtp_pack(packet, sizeof(packet), &header, samples);
    expect(mpl_receiver_push(&receiver, packet, packed, decoded, &parsed) == 1, "new session");
    expect(receiver.sessions == 2, "session count");

    mpl_jitter_init(&jitter);
    expect(mpl_jitter_push(&jitter, 2, 48, samples) == 1, "jitter push 2");
    expect(mpl_jitter_push(&jitter, 1, 24, samples) == 1, "jitter push 1");
    expect(mpl_jitter_pop(&jitter, decoded, &timestamp) == 1 && timestamp == 24, "reorder");

    mpl_mixer_init(&mixer);
    mpl_mixer_set(&mixer, 0, 1.0f, -1.0f);
    memset(samples, 0, sizeof(samples));
    samples[0] = 8388607;
    mpl_mixer_process(&mixer, samples, left, right, 1);
    expect(left[0] > 0.9f && right[0] < 0.1f, "pan left");
    left[0] = 0.8f;
    right[0] = -0.8f;
    mpl_limiter_process(left, right, 1, 0.5f);
    expect(left[0] == 0.5f && right[0] == -0.5f, "limiter");

    if (failures != 0) {
        fprintf(stderr, "%d failures\n", failures);
        return 1;
    }
    printf("ok\n");
    return 0;
}
