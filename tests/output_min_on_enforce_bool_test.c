#include <regulenta/output_min_on_enforce_bool.h>
#include <stddef.h>
#include <stdint.h>
#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

int main(void)
{
    regulenta_output_min_on_state state = {0u, 0u, 0u};
    bool output = false;

    CHECK(regulenta_output_min_on_enforce_bool(&state, true, 100u, 5u, &output));
    CHECK(output && state.on_since == 100u);
    CHECK(regulenta_output_min_on_enforce_bool(&state, true, 103u, 5u, &output));
    CHECK(output && state.on_since == 100u);
    CHECK(regulenta_output_min_on_enforce_bool(&state, false, 104u, 5u, &output));
    CHECK(output);
    CHECK(regulenta_output_min_on_enforce_bool(&state, false, 105u, 5u, &output));
    CHECK(!output);

    state.initialized = 0u;
    state.output = 0u;
    CHECK(regulenta_output_min_on_enforce_bool(&state, true, UINT32_MAX - 1u,
                                         3u, &output) && output);
    CHECK(regulenta_output_min_on_enforce_bool(&state, false, 0u, 3u, &output) && output);
    CHECK(regulenta_output_min_on_enforce_bool(&state, false, 1u, 3u, &output) && !output);

    state.initialized = 0u;
    CHECK(regulenta_output_min_on_enforce_bool(&state, true, 1u, 0u, &output) && output);
    CHECK(regulenta_output_min_on_enforce_bool(&state, false, 1u, 0u, &output) && !output);

    CHECK(!regulenta_output_min_on_enforce_bool(NULL, false, 2u, 1u, &output));
    CHECK(!regulenta_output_min_on_enforce_bool(&state, false, 2u, 1u, NULL));
    state.initialized = 2u;
    CHECK(!regulenta_output_min_on_enforce_bool(&state, false, 2u, 1u, &output));
    return 0;
}
