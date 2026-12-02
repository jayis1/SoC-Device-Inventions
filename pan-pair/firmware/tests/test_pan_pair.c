#include "pan_pair.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    pan_reading_t r = pan_pair_decode((uint32_t)101 << 18); /* 25.25 C */
    assert(r.valid && r.milli_c == 25250 && r.fault == 0);
    r = pan_pair_decode((uint32_t)0x3ffc << 18); /* -1.00 C */
    assert(r.valid && r.milli_c == -1000);
    r = pan_pair_decode((uint32_t)100 << 18 | 1U);
    assert(!r.valid && r.fault == 1);
    r = pan_pair_decode((uint32_t)100 << 18 | 0x10000U);
    assert(!r.valid);
    char out[96];
    pan_pair_format(out, 500, (pan_reading_t){25250,0,1}, (pan_reading_t){0,1,0});
    assert(strcmp(out, "500,valid,nan,00,01\n") == 0);
    puts("pan-pair tests passed");
    return 0;
}
