#include "kite_tension.h"
#include <math.h>
void kt_init(kt_state *s, float limit_n) { *s=(kt_state){.limit_n=limit_n}; }
bool kt_calibrate(kt_state *s, float zero, float known, float force) {
 if (!s || !isfinite(zero)||!isfinite(known)||!isfinite(force)||force<=0||fabsf(known-zero)<1) return false;
 s->zero_counts=zero; s->counts_per_newton=(known-zero)/force; s->peak_n=0; s->calibrated=true; return true;
}
bool kt_sample(kt_state *s, float counts, float *force) {
 if (!s||!force||!s->calibrated||!isfinite(counts)) return false;
 float n=(counts-s->zero_counts)/s->counts_per_newton;
 if (!isfinite(n)||n < -5.0f || n > 10000.0f) return false;
 if(n<0)n=0; if(n>s->peak_n)s->peak_n=n; *force=n; return true;
}
