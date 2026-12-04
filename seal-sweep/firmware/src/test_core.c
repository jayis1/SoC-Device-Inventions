#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define ADC_MAX 4095u
static uint16_t clamp_adc(int value) {
    if (value < 0) return 0;
    if (value > (int)ADC_MAX) return ADC_MAX;
    return (uint16_t)value;
}
static unsigned millivolts(uint16_t raw) {
    return ((unsigned)raw * 3300u + ADC_MAX / 2u) / ADC_MAX;
}
int main(int argc, char **argv) {
    if (argc == 2 && argv[1][0] == '-') {
        puts("Portable conversion core; Pico adapter must sample ADC0 and emit CSV.");
        return 0;
    }
    assert(clamp_adc(-1) == 0);
    assert(clamp_adc(2048) == 2048);
    assert(clamp_adc(9000) == ADC_MAX);
    assert(millivolts(0) == 0);
    assert(millivolts(ADC_MAX) == 3300);
    puts("core checks passed");
    return 0;
}
