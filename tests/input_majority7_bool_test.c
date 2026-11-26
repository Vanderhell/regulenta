#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <regulenta/input_majority7_bool.h>

int main(void)
{
    unsigned mask;
    for (mask = 0u; mask < 128u; ++mask) {
        bool v[7];
        unsigned count = 0u;
        unsigned i;
        for (i = 0u; i < 7u; ++i) {
            v[i] = (mask & (1u << i)) != 0u;
            count += (unsigned)v[i];
        }
        assert(regulenta_input_majority7_bool(v[0], v[1], v[2], v[3],
                                       v[4], v[5], v[6]) == (count >= 4u));
    }
    puts("PASS: all 128 seven-input patterns against count oracle");
    return 0;
}
