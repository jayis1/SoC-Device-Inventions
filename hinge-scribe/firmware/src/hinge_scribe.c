#include "hinge_scribe.h"

bool hs_sample(hs_state *s, bool open, uint64_t now_ms, hs_event *out) {
    if (!s || !out) return false;
    if (!s->initialized) {
        s->initialized = true; s->stable_open = open;
        s->last_change_ms = now_ms; s->last_sample_ms = now_ms;
        return false;
    }
    /* Reject clock regression; do not corrupt dwell accounting. */
    if (now_ms < s->last_sample_ms) return false;
    s->last_sample_ms = now_ms;
    if (open == s->stable_open) { s->last_change_ms = now_ms; return false; }
    if (now_ms - s->last_change_ms < s->debounce_ms) return false;
    s->stable_open = open;
    s->last_change_ms = now_ms;
    out->timestamp_ms = now_ms;
    out->door_open = open;
    return true;
}
