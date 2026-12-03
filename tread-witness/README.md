# Tread Witness

Tread Witness is a low-voltage comparative tire-tread depth logger reference design for bicycle, cart, and small-equipment tires. Its planned Pico application samples a spring-return probe coupled to a linear potentiometer and reports raw ADC data plus calibrated millimetres over USB CDC. The operator can compare positions around a tire without relying on visual wear bars. This is a measurement aid, not a roadworthiness or legal inspection instrument.

## Distinction

The repository includes force, motion, and temperature comparators, but no tire tread depth instrument. Tread Witness measures probe displacement in a tire-groove fixture; it does not infer wear from images, monitor a vehicle while driving, or control a vehicle.

## Block diagram

```text
USB 5 V -> Raspberry Pi Pico (RP2040; on-board regulator) -> USB CDC
                         GP26/ADC0 <- 10 kΩ linear potentiometer wiper
                         GP15      <- capture button to GND
                         GP14      -> status LED + 1 kΩ -> GND
3V3 -------------------------------> potentiometer end terminals
GND -------------------------------> potentiometer end terminal/button return
```

## Hardware and pinout

Use a Raspberry Pi Pico (SC0915) module, powered only from its USB connector. Its 3V3 output excites a 10 kΩ linear potentiometer mechanically coupled to a 0–10 mm spring-return probe. GP26/ADC0 measures the wiper; GP15 uses the Pico's internal pull-up for a normally-open capture button; GP14 drives a status LED through 1 kΩ. Keep the analog wiper between GND and 3V3. Do not connect any vehicle wiring, external supply, or 5 V signal.

The 0–10 mm travel and 10 kΩ sensor are design targets: choose a mechanically suitable potentiometer and verify its usable linear travel, repeatability, and mounting before relying on readings. The Pico ADC is not a precision metrology ADC. USB 5 V is regulated on the Pico; no battery, charger, or exposed high voltage is present. Estimated input current is below 100 mA (Pico board plus indicator); confirm on the assembled unit.

| Pico pin | Signal | Connection |
|---|---|---|
| 36 / 3V3(OUT) | Sensor excitation | Potentiometer high end |
| 33 / GND | Ground | Pot low end and button return |
| 31 / GP26 / ADC0 | Probe position | Pot wiper |
| 20 / GP15 | Capture | Button to ground; internal pull-up |
| 19 / GP14 | Indicator | 1 kΩ then LED to ground |
| USB | Power + data | Host USB CDC |

## Schematic

`schematic/netlist.md` is the authoritative connectivity drawing for this reference design. It is not a native KiCad schematic or fabrication package; KiCad CLI was not available during this run. No PCB layout or manufacturing files are supplied. Convert and ERC-check a KiCad design before fabrication.

## BOM

| Ref | Qty | Part | Package / requirement |
|---|---:|---|---|
| U1 | 1 | Raspberry Pi Pico SC0915 | Module; RP2040 |
| RV1 | 1 | 10 kΩ linear potentiometer | Mechanical coupling to 0–10 mm probe; linear taper, low-noise wiper |
| SW1 | 1 | Momentary normally-open button | Through-hole or panel mount |
| D1 | 1 | Low-current LED | 3 or 5 mm |
| R1 | 1 | 1 kΩ resistor | 0603 or through-hole, LED limiter |
| C1 | 1 | 100 nF ceramic | Across potentiometer excitation near connector |
| J1 | 1 | USB cable | Pico connector, power/data |
| J2 | 1 | 3-pin sensor connector | 3V3, wiper, GND; keyed preferred |
| J3 | 1 | 2-pin button connector | GP15, GND |

Generic passive ratings are specified; exact vendor sourcing and stock were not checked. Potentiometer linearity and probe geometry dominate the measurement error and require characterization.

## Firmware

The portable C core in `firmware/` converts raw ADC counts to voltage and optionally to millimetres using two-point calibration. Build and run its host tests:

```sh
cmake -S firmware -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The core is not a complete Pico SDK application. A hardware adapter must sample GP26, debounce GP15, drive GP14, and implement USB CDC. Pico SDK 2.x is the intended target; no SDK target build or UF2 is included. Each captured row should include raw ADC count and voltage even when calibration is absent. Calibration uses two known probe positions; never imply calibration traceability without a reference gauge.

## Assembly and use

Mount the probe so it contacts the groove floor without forcing the tire carcass or damaging the tread. Couple its motion to the potentiometer over the specified range; provide a mechanical stop before the pot reaches either end. Wire only the low-voltage Pico signals listed above. With power disconnected, check for shorts; then power over USB and verify the wiper remains within 0–3.3 V throughout travel. Confirm the probe returns freely and that the fixture seats repeatably. Calibrate at two known positions with a suitable gauge, capture several locations around the tire, and compare readings. Keep the reference positions and tire/location labels in the host-side record.

## USB CDC record/API

The eventual adapter should accept `CAL <raw0> <mm0> <raw1> <mm1>` and emit newline-terminated CSV records:

`sample,raw_adc,millivolts,depth_mm,calibrated`

The current portable library exposes `tw_voltage_mv`, `tw_depth_mm`, and `tw_valid_calibration`; see `docs/API.md`. CSV transport and command parsing are not implemented in the core. Reject out-of-range ADC counts and invalid calibration instead of emitting a plausible depth.

## Verification and limitations

Host C build/tests cover conversion, calibration, bounds, and invalid calibration. The Pico SDK adapter, KiCad ERC, physical assembly, calibration repeatability, tire-fit ergonomics, and accuracy have not been verified. This is a prototype reference, not a substitute for manufacturer wear indicators, local inspection rules, or professional tire assessment. Author: jayis1.
