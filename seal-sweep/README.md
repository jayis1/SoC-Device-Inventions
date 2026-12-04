# Seal Sweep

USB-powered magnetic-field profile logger for comparing the magnetic strip along a refrigerator or cabinet door seal. A handheld non-magnetic sled carries a linear Hall sensor at a repeatable stand-off; the RP2040 samples its analog output and exports position-tagged readings as USB CDC CSV. It helps locate relative weak spots or discontinuities for inspection. It does not measure leak rate, certify a seal, or replace a paper-pull/pressure test.

Status: reference design; host core build/test verified, target firmware integration and physical hardware unverified. No PCB is supplied.

## Architecture

USB 5 V → Raspberry Pi Pico (on-board regulator) → 3.3 V Hall sensor. Sensor analog output → Pico ADC0/GP26. A quadrature handwheel encoder (A/B on GP14/15) provides relative travel ticks; GP2 button marks scan start/end. USB CDC emits `tick,adc_raw,millivolts` records. Scan manually in one direction at a steady pace with the sensor sled kept at a fixed gap and orientation. Repeat scans in the same fixture; compare profiles, not absolute magnetic strength.

The concept differs from magnetic door-cycle or hinge-angle devices: it samples a spatial profile along a flexible magnetic gasket rather than detecting discrete open/closed events or mechanical motion.

## Parts and connections

See `hardware/BOM.csv` and `schematic/netlist.md`. Raspberry Pi Pico (RP2040 board) runs at 3.3 V I/O. Use a linear Hall sensor explicitly rated for 3.3 V supply and analog output; an SS49E variant may require a higher supply, so do not substitute without checking its datasheet. The design specifies TI DRV5032? No: that is a digital switch and is NOT compatible. Select a documented ratiometric linear analog Hall sensor such as Diodes AH49E-FA-7 (confirm exact suffix/package and supply range before procurement); this is a reference design, not procurement-validated.

Pin map (Pico board numbering): GP26/ADC0 analog Hall output; GP14 encoder A; GP15 encoder B; GP2 active-low mark button; 3V3(OUT) sensor supply; GND common. 100 nF local bypass at sensor. ADC input must remain between 0 and 3.3 V; do not connect 5 V analog outputs. Encoder contacts are pulled up internally and switch to GND.

## Build and use

Portable core is in `firmware/`. Run `cmake -S firmware -B build && cmake --build build && ctest --test-dir build --output-on-failure` (host logic tests, not a Pico image). Target adapter requirements are in `docs/API.md`; integrate with Pico SDK 2.x and use ADC0 plus GPIO edge/timer sampling before flashing a Pico. Mount the sensor face parallel to the gasket, fixed in a nonmagnetic sled. Start a scan, move steadily, mark its end, then save CSV. Script `scripts/profile.py FILE.csv` reports basic min/max/span; it does not infer a leak.

## Power and limits

USB only; no battery or charger. Pico board regulation supplies the sensor at 3.3 V. No external loads. ADC response depends on sensor part, temperature, gap, nearby steel, magnet orientation, and scan speed. The encoder records relative ticks, not calibrated distance; calibrate ticks/mm with a measured travel if a distance axis is needed. No quantitative acceptance threshold is specified. Keep away from magnetic storage and implanted medical devices as a general precaution around magnets/sensors.

## Validation and authorship

Netlist is a wiring reference, not a native KiCad schematic or fabrication package. Verify the selected exact Hall sensor datasheet, output range, and pin order before wiring. Firmware core has host tests only; no target build, calibration, or hardware test is claimed. MIT. Authored by [jayis1](https://github.com/jayis1).
