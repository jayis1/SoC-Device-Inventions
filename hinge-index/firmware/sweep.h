#include <stdbool.h>
#include <stdint.h>

typedef struct { bool active; bool have; int32_t previous; int32_t minimum; int32_t maximum; } sweep_t;
void sweep_reset(sweep_t *s);
void sweep_start(sweep_t *s);
void sweep_stop(sweep_t *s);
bool sweep_push(sweep_t *s, uint16_t raw, int32_t *relative_tenths);
