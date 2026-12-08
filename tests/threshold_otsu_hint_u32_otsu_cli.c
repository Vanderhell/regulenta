#include <regulenta/threshold_otsu_hint_u32.h>
#include <stdint.h>
#ifdef ESP_PLATFORM
int main(void)
{
    uint32_t histogram[256] = {0u};
    uint32_t threshold = UINT32_C(0xDEADBEEF);
    histogram[0] = 1u;
    histogram[255] = 1u;
    if (!regulenta_threshold_otsu_hint_u32(histogram, &threshold)) return 1;
    return threshold == 0u ? 0 : 2;
}
#else
#include <stdio.h>
#if defined(_WIN32)
#include <fcntl.h>
#include <io.h>
#endif

int main(void)
{
    uint32_t histogram[256];
    uint32_t result[2];
#if defined(_WIN32)
    (void)_setmode(_fileno(stdin), _O_BINARY);
    (void)_setmode(_fileno(stdout), _O_BINARY);
#endif
    for (;;) {
        size_t read_count = fread(histogram, sizeof histogram, 1u, stdin);
        if (read_count == 0u) return ferror(stdin) ? 1 : 0;
        result[1] = UINT32_C(0xDEADBEEF);
        result[0] = regulenta_threshold_otsu_hint_u32(histogram, &result[1]) ? 1u : 0u;
        if (fwrite(result, sizeof result, 1u, stdout) != 1u) return 2;
    }
}

#endif /* ESP_PLATFORM */
