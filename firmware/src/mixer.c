#include "mpl/mixer.h"

#include <math.h>

void mpl_mixer_init(mpl_mixer *mixer)
{
    int channel;

    if (mixer == NULL) {
        return;
    }
    for (channel = 0; channel < MPL_CHANNELS; channel++) {
        mixer->gain[channel] = 0.0f;
        mixer->pan[channel] = 0.0f;
    }
}

void mpl_mixer_set(mpl_mixer *mixer, int channel, float gain, float pan)
{
    if (mixer == NULL || channel < 0 || channel >= MPL_CHANNELS) {
        return;
    }
    if (gain < 0.0f) {
        gain = 0.0f;
    }
    if (gain > 1.0f) {
        gain = 1.0f;
    }
    if (pan < -1.0f) {
        pan = -1.0f;
    }
    if (pan > 1.0f) {
        pan = 1.0f;
    }
    mixer->gain[channel] = gain;
    mixer->pan[channel] = pan;
}

void mpl_mixer_process(const mpl_mixer *mixer, const int32_t *input, float *left, float *right,
                       int frames)
{
    int frame;
    int channel;

    if (mixer == NULL || input == NULL || left == NULL || right == NULL || frames < 0) {
        return;
    }

    for (frame = 0; frame < frames; frame++) {
        float sum_l = 0.0f;
        float sum_r = 0.0f;
        for (channel = 0; channel < MPL_CHANNELS; channel++) {
            float sample = (float)input[frame * MPL_CHANNELS + channel] / 8388608.0f;
            float pan = mixer->pan[channel];
            float angle = (pan + 1.0f) * 0.25f * 3.14159265358979323846f;
            float gain = mixer->gain[channel] * sample;
            sum_l += gain * cosf(angle);
            sum_r += gain * sinf(angle);
        }
        left[frame] = sum_l;
        right[frame] = sum_r;
    }
}

void mpl_limiter_process(float *left, float *right, int frames, float ceiling)
{
    int frame;

    if (left == NULL || right == NULL || frames < 0) {
        return;
    }
    if (ceiling <= 0.0f) {
        ceiling = 0.0f;
    }

    for (frame = 0; frame < frames; frame++) {
        if (left[frame] > ceiling) {
            left[frame] = ceiling;
        } else if (left[frame] < -ceiling) {
            left[frame] = -ceiling;
        }
        if (right[frame] > ceiling) {
            right[frame] = ceiling;
        } else if (right[frame] < -ceiling) {
            right[frame] = -ceiling;
        }
    }
}
