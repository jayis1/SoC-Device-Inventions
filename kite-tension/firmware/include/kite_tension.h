#ifndef KITE_TENSION_H
#define KITE_TENSION_H
#include <stdbool.h>
typedef struct { float zero_counts, counts_per_newton, peak_n, limit_n; bool calibrated; } kt_state;
void kt_init(kt_state *s, float limit_n);
bool kt_calibrate(kt_state *s, float zero_counts, float known_counts, float known_force_n);
bool kt_sample(kt_state *s, float counts, float *force_n);
#endif
