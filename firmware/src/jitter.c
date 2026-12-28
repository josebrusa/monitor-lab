#include "mpl/jitter.h"

#include <string.h>

void mpl_jitter_init(mpl_jitter *jitter)
{
    if (jitter == NULL) {
        return;
    }
    memset(jitter, 0, sizeof(*jitter));
}

int mpl_jitter_push(mpl_jitter *jitter, uint16_t sequence, uint32_t timestamp, const int32_t *samples)
{
    int i;
    int free_slot = -1;

    if (jitter == NULL || samples == NULL) {
        return -1;
    }

    if (!jitter->have_next) {
        jitter->have_next = 1;
        jitter->next_sequence = sequence;
    } else if (!jitter->started &&
               (uint16_t)(jitter->next_sequence - sequence) < 0x8000u &&
               sequence != jitter->next_sequence) {
        jitter->next_sequence = sequence;
    }

    if ((uint16_t)(sequence - jitter->next_sequence) > 0x8000u) {
        return 0;
    }

    for (i = 0; i < MPL_JITTER_SLOTS; i++) {
        if (jitter->slots[i].used && jitter->slots[i].sequence == sequence) {
            return 0;
        }
        if (!jitter->slots[i].used && free_slot < 0) {
            free_slot = i;
        }
    }

    if (free_slot < 0) {
        jitter->overflow++;
        return -1;
    }

    jitter->slots[free_slot].used = 1;
    jitter->slots[free_slot].sequence = sequence;
    jitter->slots[free_slot].timestamp = timestamp;
    memcpy(jitter->slots[free_slot].samples, samples, sizeof(jitter->slots[free_slot].samples));
    return 1;
}

int mpl_jitter_pop(mpl_jitter *jitter, int32_t *samples, uint32_t *timestamp)
{
    int i;

    if (jitter == NULL || samples == NULL || !jitter->have_next) {
        return 0;
    }

    for (i = 0; i < MPL_JITTER_SLOTS; i++) {
        if (jitter->slots[i].used && jitter->slots[i].sequence == jitter->next_sequence) {
            memcpy(samples, jitter->slots[i].samples, sizeof(jitter->slots[i].samples));
            if (timestamp != NULL) {
                *timestamp = jitter->slots[i].timestamp;
            }
            jitter->slots[i].used = 0;
            jitter->started = 1;
            jitter->next_sequence = (uint16_t)(jitter->next_sequence + 1);
            return 1;
        }
    }

    jitter->underrun++;
    jitter->next_sequence = (uint16_t)(jitter->next_sequence + 1);
    memset(samples, 0, sizeof(int32_t) * MPL_CHANNELS * MPL_SAMPLES_PER_PACKET);
    if (timestamp != NULL) {
        *timestamp = 0;
    }
    return -1;
}
