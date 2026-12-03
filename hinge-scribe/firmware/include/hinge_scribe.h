#ifndef HINGE_SCRIBE_H
#define HINGE_SCRIBE_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { uint64_t timestamp_ms; bool door_open; } hs_event;
typedef struct { bool initialized, stable_open; uint64_t last_change_ms, last_sample_ms; uint32_t debounce_ms; } hs_state;
/* Call with sampled logical state (true=open). Returns true only on accepted edge. */
bool hs_sample(hs_state *s, bool open, uint64_t now_ms, hs_event *out);
#endif
