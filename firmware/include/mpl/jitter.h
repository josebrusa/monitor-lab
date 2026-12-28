#ifndef MPL_JITTER_H
#define MPL_JITTER_H

#include <stdint.h>

#include "mpl/rtp.h"

#define MPL_JITTER_SLOTS 8

typedef struct {
    int used;
    uint16_t sequence;
    uint32_t timestamp;
    int32_t samples[MPL_CHANNELS * MPL_SAMPLES_PER_PACKET];
} mpl_jitter_slot;

typedef struct {
    int have_next;
    int started;
    uint16_t next_sequence;
    uint32_t underrun;
    uint32_t overflow;
    mpl_jitter_slot slots[MPL_JITTER_SLOTS];
} mpl_jitter;

void mpl_jitter_init(mpl_jitter *jitter);
int mpl_jitter_push(mpl_jitter *jitter, uint16_t sequence, uint32_t timestamp, const int32_t *samples);
int mpl_jitter_pop(mpl_jitter *jitter, int32_t *samples, uint32_t *timestamp);

#endif
