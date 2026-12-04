# API and target adapter

The host portable core currently validates ADC clamping and conversion to millivolts; it is not target firmware. A Pico SDK adapter should:

1. Initialize ADC0 on GP26, GP14/15 encoder inputs with pull-ups, and GP2 mark input with pull-up.
2. Sample ADC at a bounded fixed rate (recommended starting point 20 Hz) only while scan mode is active. Debounce marks and decode encoder quadrature in a short GPIO callback; avoid printing in interrupt context.
3. Emit `tick,adc_raw,millivolts` over USB CDC. Tick is signed relative encoder count from scan start; raw ADC is 0–4095. Formula: `round(raw * 3300 / 4095)` assumes the Pico ADC reference is nominal 3.3 V and is indicative only, not a calibrated voltage.
4. On USB backpressure or malformed state, stop sampling safely and report an error rather than buffering without bound. Power-cycle clears session state. No flash writes are required.

This adapter is a requirement, not included or target-verified. Keep sensor analog output inside the ADC rail and verify the chosen sensor datasheet.
