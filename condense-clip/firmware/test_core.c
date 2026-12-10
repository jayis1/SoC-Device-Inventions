#include "condense_clip.h"
#include <assert.h>
int main(void) {
    cc_event e;
    cc_reset();
    assert(!cc_sample(3000, 2000, true, 0, &e));
    assert(!cc_sample(1700, 2000, true, 1000, &e));
    assert(!cc_sample(1700, 2000, true, 2000, &e));
    assert(cc_sample(1700, 2000, true, 3000, &e) && e.type == CC_WET);
    assert(!cc_sample(2000, 2010, true, 4000, &e));
    assert(!cc_sample(2300, 2010, true, 5000, &e));
    assert(!cc_sample(2300, 2010, true, 6000, &e));
    assert(cc_sample(2300, 2010, true, 7000, &e) && e.type == CC_DRY);
    assert(cc_sample(0, 0, false, 8000, &e) && e.type == CC_PROBE_ERROR);
    assert(!cc_sample(0, 0, true, 9000, 0));
    return 0;
}
