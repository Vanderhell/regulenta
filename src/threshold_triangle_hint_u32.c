#include <regulenta/threshold_triangle_hint_u32.h>

#include <stddef.h>

bool regulenta_threshold_triangle_hint_u32(const uint32_t histogram[256],
                                    uint32_t *threshold)
{
    uint32_t low = 0u;
    uint32_t high = 255u;
    uint32_t peak = 0u;
    uint32_t peak_count = 0u;
    uint32_t i;
    uint32_t left_span;
    uint32_t right_span;
    uint32_t best_bin;
    int64_t best_score = 0;

    if (histogram == NULL || threshold == NULL) {
        return false;
    }
    while (low < 256u && histogram[low] == 0u) {
        ++low;
    }
    if (low == 256u) {
        return false;
    }
    while (histogram[high] == 0u) {
        --high;
    }
    peak = low;
    peak_count = histogram[low];
    for (i = low + 1u; i <= high; ++i) {
        if (histogram[i] > peak_count) {
            peak = i;
            peak_count = histogram[i];
        }
    }
    if (low == high) {
        *threshold = low;
        return true;
    }

    left_span = peak - low;
    right_span = high - peak;
    if (left_span < right_span) {
        uint32_t width = right_span;
        uint32_t end_count = histogram[high];
        uint32_t rise = peak_count - end_count;
        uint32_t x = high;
        uint64_t offset = 0u;
        bool have_score = false;
        best_bin = high;
        for (;;) {
            int64_t score = (int64_t)((uint64_t)rise * offset) -
                            (int64_t)width * ((int64_t)histogram[x] -
                                              (int64_t)end_count);
            if (!have_score || score > best_score) {
                best_score = score;
                best_bin = x;
                have_score = true;
            }
            if (x == peak + 1u) {
                break;
            }
            --x;
            ++offset;
        }
    } else {
        uint32_t width = left_span;
        uint32_t end_count = histogram[low];
        uint32_t rise = peak_count - end_count;
        uint32_t x = low;
        uint64_t offset = 0u;
        bool have_score = false;
        best_bin = low;
        for (;;) {
            int64_t score = (int64_t)((uint64_t)rise * offset) -
                            (int64_t)width * ((int64_t)histogram[x] -
                                              (int64_t)end_count);
            if (!have_score || score > best_score) {
                best_score = score;
                best_bin = x;
                have_score = true;
            }
            if (x + 1u == peak) {
                break;
            }
            ++x;
            ++offset;
        }
    }
    *threshold = best_bin;
    return true;
}
