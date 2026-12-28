#ifndef MPL_MIXER_H
#define MPL_MIXER_H

#include <stdint.h>

#include "mpl/rtp.h"

typedef struct {
    float gain[MPL_CHANNELS];
    float pan[MPL_CHANNELS];
} mpl_mixer;

void mpl_mixer_init(mpl_mixer *mixer);
void mpl_mixer_set(mpl_mixer *mixer, int channel, float gain, float pan);
void mpl_mixer_process(const mpl_mixer *mixer, const int32_t *input, float *left, float *right,
                       int frames);
void mpl_limiter_process(float *left, float *right, int frames, float ceiling);

#endif
