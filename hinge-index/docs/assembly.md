# Build, assembly and test notes

Refer to the root device README for the pin map and safety limitations. Pico module powers the 3.3 V sensor from its 3V3(OUT) pin. Avoid connecting USB and any external 5 V source simultaneously. Validate sensor breakout pull-ups before installing BOM options.

Bring-up: with USB unplugged, check for shorts between 3V3 and GND. Connect sensor and button, then apply USB. The sensor should respond at 7-bit I2C address 0x36. If not, stop the acquisition, inspect connector orientation, voltage, and SDA/SCL continuity; firmware emits I2C_ERROR and stops sampling. Mount the magnet only after verifying the sensor board's own recommended gap and alignment. Test first against a known-angle jig; no accuracy claim is made before calibration.
