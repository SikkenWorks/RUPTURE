#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_bandwaves.h"

/* Every old threshold is a multiple of 2^25 minus one. Both selectors
 * depend only on bits 25..31 (bit 24 in the new selector is forced on). */
static unsigned reference(uint32_t pitch) {
    for (unsigned level = 0; level < 6; ++level) {
        if (pitch > (0x3fffffffu >> level)) return level;
    }
    return 6;
}

int main(void) {
    for (unsigned bucket = 0; bucket < 128; ++bucket) {
        uint32_t first = (uint32_t)bucket << 25;
        uint32_t last = first | 0x01ffffffu;
        assert(ru_wave_band(first) == reference(first));
        assert(ru_wave_band(last) == reference(last));
    }
    puts("PASS all 128 pitch buckets, both endpoints");
}
