#ifndef PAN_PAIR_H
#define PAN_PAIR_H
#include <stdint.h>
typedef struct { int32_t milli_c; uint8_t fault; uint8_t valid; } pan_reading_t;
pan_reading_t pan_pair_decode(uint32_t frame);
void pan_pair_format(char *out, unsigned long ms, pan_reading_t a, pan_reading_t b);
#endif
