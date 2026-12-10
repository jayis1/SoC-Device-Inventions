# Portable core API

`condense_clip.h` exposes `cc_sample`, `cc_reset`, threshold constants, and `cc_event`.

- ADC input: 0–4095 normalized RP2040 12-bit reading. Lower values indicate conductive wetting for the documented divider.
- Temperature: signed centi-degrees C, supplied by caller; validity is explicit.
- Time: caller-provided milliseconds; no internal timer or blocking I/O.
- Confirmation: three consecutive samples crossing the active threshold. Wet uses `CC_WET_ADC` (1800); dry recovery uses `CC_DRY_ADC` (2200). Adjust after installation-specific calibration.
- Events: `CC_WET`, `CC_DRY`, `CC_PROBE_ERROR`; otherwise return false and `CC_NONE`.
- A null event pointer safely returns false. Call `cc_reset()` between sessions.

The core is not thread-safe and assumes serialized calls. Temperature acquisition, ADC conversion, JSON serialization, USB transfer, and sensor-driver recovery are application responsibilities. Probe failure emits an error event each call until the application throttles it.
