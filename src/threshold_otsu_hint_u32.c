#include <regulenta/threshold_otsu_hint_u32.h>
#include <stddef.h>

typedef struct { uint32_t w[4]; } u128_words;
typedef struct { uint32_t w[8]; } u256_words;

/* Multiply little-endian base-2^32 integers. The largest
 * products use at most nine result words (score cross-products are <2^256). */
static void mul_words(const uint32_t *a, size_t na,
                      const uint32_t *b, size_t nb,
                      uint32_t out[9])
{
    size_t i, j;
    for (i = 0u; i < 9u; ++i) out[i] = 0u;
    for (i = 0u; i < na; ++i) {
        uint64_t carry = 0u;
        for (j = 0u; j < nb; ++j) {
            size_t k = i + j;
            uint64_t product = (uint64_t)a[i] * b[j] + out[k] + carry;
            out[k] = (uint32_t)product;
            carry = product >> 32;
        }
        j = i + nb;
        while (carry != 0u && j < 9u) {
            uint64_t sum = (uint64_t)out[j] + carry;
            out[j] = (uint32_t)sum;
            carry = sum >> 32;
            ++j;
        }
    }
}

static size_t used_words(const uint32_t *a, size_t capacity)
{
    while (capacity > 0u && a[capacity - 1u] == 0u) --capacity;
    return capacity;
}

static void mul_u64(uint64_t a, uint64_t b, u128_words *out)
{
    uint32_t aw[2], bw[2], product[9];
    size_t i;
    aw[0] = (uint32_t)a; aw[1] = (uint32_t)(a >> 32);
    bw[0] = (uint32_t)b; bw[1] = (uint32_t)(b >> 32);
    mul_words(aw, 2u, bw, 2u, product);
    for (i = 0u; i < 4u; ++i) out->w[i] = product[i];
}

static int cmp_u128(const u128_words *a, const u128_words *b)
{
    size_t i = 4u;
    while (i > 0u) {
        --i;
        if (a->w[i] < b->w[i]) return -1;
        if (a->w[i] > b->w[i]) return 1;
    }
    return 0;
}

static void sub_u128(const u128_words *a, const u128_words *b,
                     u128_words *out)
{
    size_t i;
    uint64_t borrow = 0u;
    for (i = 0u; i < 4u; ++i) {
        uint64_t subtrahend = (uint64_t)b->w[i] + borrow;
        uint64_t minuend = a->w[i];
        out->w[i] = (uint32_t)(minuend - subtrahend);
        borrow = (minuend < subtrahend) ? 1u : 0u;
    }
}

static void abs_difference(const u128_words *a, const u128_words *b,
                           u128_words *out)
{
    if (cmp_u128(a, b) >= 0) sub_u128(a, b, out);
    else sub_u128(b, a, out);
}

static void square_u128(const u128_words *a, u256_words *out)
{
    uint32_t product[9];
    size_t i;
    mul_words(a->w, used_words(a->w, 4u),
              a->w, used_words(a->w, 4u), product);
    for (i = 0u; i < 8u; ++i) out->w[i] = product[i];
}

static int cmp_products(const u256_words *a, const u128_words *b,
                        const u256_words *c, const u128_words *d)
{
    uint32_t left[9], right[9];
    mul_words(a->w, used_words(a->w, 8u),
              b->w, used_words(b->w, 4u), left);
    mul_words(c->w, used_words(c->w, 8u),
              d->w, used_words(d->w, 4u), right);
    {
        size_t i = 9u;
        while (i > 0u) {
            --i;
            if (left[i] < right[i]) return -1;
            if (left[i] > right[i]) return 1;
        }
    }
    return 0;
}

bool regulenta_threshold_otsu_hint_u32(const uint32_t histogram[256],
                                uint32_t *threshold_out)
{
    uint64_t total = 0u, total_moment = 0u;
    uint64_t lower_count = 0u, lower_moment = 0u;
    u256_words best_numerator;
    u128_words best_denominator;
    int have_best = 0;
    uint32_t best_threshold = 0u;
    size_t i;

    if (histogram == NULL || threshold_out == NULL) return false;
    for (i = 0u; i < 256u; ++i)
        if (threshold_out == &histogram[i]) return false;
    for (i = 0u; i < 256u; ++i) {
        total += histogram[i];
        total_moment += (uint64_t)i * histogram[i];
    }
    if (total == 0u) return false;

    for (i = 0u; i < 255u; ++i) {
        u128_words total_lower_moment, lower_total_moment, difference;
        u128_words denominator;
        u256_words numerator;
        uint64_t upper_count;
        lower_count += histogram[i];
        lower_moment += (uint64_t)i * histogram[i];
        upper_count = total - lower_count;
        if (lower_count == 0u || upper_count == 0u) continue;

        /* Otsu score is D^2/(N^2*w0*w1); omit the constant N^2. */
        mul_u64(total, lower_moment, &total_lower_moment);
        mul_u64(lower_count, total_moment, &lower_total_moment);
        abs_difference(&total_lower_moment, &lower_total_moment, &difference);
        square_u128(&difference, &numerator);
        mul_u64(lower_count, upper_count, &denominator);

        if (!have_best || cmp_products(&numerator, &best_denominator,
                                       &best_numerator, &denominator) > 0) {
            best_numerator = numerator;
            best_denominator = denominator;
            best_threshold = (uint32_t)i;
            have_best = 1;
        }
    }
    if (!have_best) return false;
    *threshold_out = best_threshold;
    return true;
}
