#include "mpl/generator.h"

#include "mpl/rtp.h"

#include <math.h>

void mpl_generator_fill(int32_t *samples, uint32_t start_sample, int32_t amplitude)
{
    int channel;
    int index;

    if (samples == NULL) {
        return;
    }
    if (amplitude < 0) {
        amplitude = 0;
    }
    if (amplitude > 8388607) {
        amplitude = 8388607;
    }

    for (index = 0; index < MPL_SAMPLES_PER_PACKET; index++) {
        uint32_t n = start_sample + (uint32_t)index;
        for (channel = 0; channel < MPL_CHANNELS; channel++) {
            double frequency = 200.0 + 100.0 * (double)channel;
            double phase = 2.0 * 3.14159265358979323846 * frequency * (double)n / (double)MPL_SAMPLE_RATE;
            double value = (double)amplitude * sin(phase);
            samples[index * MPL_CHANNELS + channel] = (int32_t)lrint(value);
        }
    }
}
