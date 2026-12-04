# Kite Tension

A ground-side, inline tether-load monitor for recreational kite testing. It measures line tension continuously, shows peak and live load locally, and emits an adjustable warning tone before the pilot reaches a chosen test limit. It is an instrument for controlled, low-wind experiments—not a flight-safety device, rescue system, or substitute for line-rating judgment.

## Design status

Reference design, not fabricated or calibrated. Firmware core is portable C and host-testable; Pico GPIO/ADC/display integration remains a bring-up task. The schematic folder contains a pin-level netlist specification, not a validated KiCad schematic or fabrication package. Do not rely on its threshold for safety-critical decisions.

## Novelty

The repository has many load-cell comparators (for example Knot Witness and Mate Trace), but those are offline fixture measurements. Kite Tension is a live inline tether monitor with a real-time threshold cue and a defined attachment/load path. It does not duplicate passive switch, motion, or material test loggers.

## Architecture

```text
Kite tether -> rated inline S-beam load cell -> HX711 -> RP2040 Pico
                                                    |-> 128x64 I2C OLED
                                                    |-> piezo warning output
                                                    |-> USB CDC status stream
```

The instrument is USB-powered (5 V), with the Pico's onboard 3.3 V rail powering logic. The load cell is a commercial 50 kg full-bridge cell; the HX711 board uses its regulated bridge excitation output. No battery charger or wireless radio is present. Select a load cell, shackles, and attachment hardware with working-load rating appropriate to the kite and keep all loads below the weakest component rating. The 50 kg sensor rating is not a recommended operating load.

## Pin assignments

| Pico GPIO | Connection | Notes |
|---|---|---|
| GP2 | HX711 DOUT | Digital input |
| GP3 | HX711 SCK | Clock output; hold low between reads |
| GP4 | OLED SDA | I2C0, 3.3 V pull-ups |
| GP5 | OLED SCL | I2C0, 3.3 V pull-ups |
| GP15 | Piezo driver input | Drive a transistor stage; do not connect a high-current sounder directly |
| GND | HX711, OLED, driver ground | Common logic ground |
| VSYS | USB 5 V input | Pico USB supply; no external supply connected simultaneously |

## Measurement and user interface

The HX711's 24-bit output is treated as signed, offset-tared counts. A stored calibration factor converts counts into newtons. The display presents live load, session peak, and threshold state; a long button press (button input reserved for GP14) tares only when the load is stable. A short press cycles the warning threshold. Firmware must reject saturated readings and report sensor fault rather than silently displaying zero. The warning is a convenience cue, not a guaranteed response-time or overload protection mechanism.

USB CDC emits newline-delimited records:

```json
{"ms":1234,"force_n":18.42,"peak_n":22.10,"state":"OK"}
```

No network service or personal data collection is used. Values are raw calibrated measurements; accuracy depends on the load cell, mounting, calibration, temperature, and off-axis loading.

## BOM

See `hardware/BOM.csv`. Choose a load cell and mechanical links with documented safe working load; the illustrative 50 kg rated sensor does not certify the assembled tether path. Use a protected, low-voltage USB supply only. The piezo uses a small NPN transistor and base resistor.

## Assembly and calibration

1. Assemble the Pico, HX711 module, OLED, and piezo driver on a low-voltage prototype board; follow the netlist in `schematic/netlist.md`.
2. Mount the load cell between rated clevises so the force is axial. Never drill, bend, or side-load the sensing beam.
3. With no load attached, tare; apply known weights through a safe, guarded fixture at multiple points, and determine counts-per-newton. Keep people clear of suspended masses.
4. Check zero return, increasing/decreasing hysteresis, and warning behavior before attaching to a kite line. Repeat calibration after changing mounting hardware.
5. Begin with a low-force, grounded test fixture. Stop if readings drift, saturate, or differ materially from a known reference.

## Firmware

`firmware/src/kite_tension.c` is a hardware-independent C measurement core. Build and run its host tests with:

```sh
cmake -S firmware -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Target integration is not yet included; do not treat the host core build as a Pico firmware image. A future target port should use the Pico SDK, add bounded HX711 timeout handling, watchdog policy, and display/USB drivers, then document its exact SDK version and flash procedure.

## Limitations and safety

This design has not been electrically validated, calibrated, tested outdoors, or reviewed for mechanical failure. A sensor failure, broken wire, frozen display, or missed warning can occur. Keep the line load within the rating of every mechanical component, wear eye protection during bench tests, and never place a person in the line of a tensioned kite tether. The device is not certified, and no accuracy or safety claim is made.
