#include "hinge_scribe.h"
#include <assert.h>
int main(void) {
 hs_state s = {.debounce_ms=25}; hs_event e;
 assert(!hs_sample(&s, false, 100, &e));
 assert(!hs_sample(&s, true, 110, &e));
 assert(!hs_sample(&s, false, 120, &e)); /* bounce */
 assert(!hs_sample(&s, true, 130, &e));
 assert(hs_sample(&s, true, 155, &e));
 assert(e.door_open && e.timestamp_ms==155);
 assert(!hs_sample(&s, false, 150, &e)); /* clock regression */
 assert(hs_sample(&s, false, 180, &e));
 assert(!e.door_open && e.timestamp_ms==180);
 return 0;
}
