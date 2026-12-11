#include "sweep.h"
#include <stdlib.h>

void sweep_reset(sweep_t *s) { *s = (sweep_t){0}; }
void sweep_start(sweep_t *s) { sweep_reset(s); s->active = true; }
void sweep_stop(sweep_t *s) { s->active = false; }
bool sweep_push(sweep_t *s, uint16_t raw, int32_t *relative_tenths) {
    if (!s || !relative_tenths || !s->active || raw >= 4096) return false;
    int32_t angle = (int32_t)raw * 3600 / 4096;
    if (!s->have) { s->have = true; s->previous = angle; s->minimum = s->maximum = 0; *relative_tenths = 0; return true; }
    int32_t delta = angle - (s->previous % 3600);
    if (delta > 1800) delta -= 3600;
    if (delta < -1800) delta += 3600;
    s->previous += delta;
    if (s->previous < s->minimum) s->minimum = s->previous;
    if (s->previous > s->maximum) s->maximum = s->previous;
    *relative_tenths = s->previous;
    return true;
}
