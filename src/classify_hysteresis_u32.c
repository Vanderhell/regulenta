#include <regulenta/classify_hysteresis_u32.h>
#include <stddef.h>
bool regulenta_classify_hysteresis_u32(const uint32_t *scores, uint8_t count,
                                uint8_t current_class,
                                uint32_t min_switch_delta,
                                uint8_t *next_class)
{
    uint8_t i;
    uint8_t challenger = current_class;
    uint32_t current_score;
    uint32_t challenger_score;
    if (scores == NULL || next_class == NULL || count < 2u ||
        count > REGULENTA_CLASSIFY_HYSTERESIS_MAX_CLASSES || current_class >= count) {
        return false;
    }
    current_score = scores[current_class];
    challenger_score = current_score;
    for (i = 0u; i < count; ++i) {
        if (i != current_class && scores[i] > challenger_score) {
            challenger = i;
            challenger_score = scores[i];
        }
    }
    if (challenger != current_class &&
        challenger_score - current_score >= min_switch_delta) {
        *next_class = challenger;
    } else {
        *next_class = current_class;
    }
    return true;
}
