# Hinge Index

Offline cabinet-door hinge motion comparator built around a Raspberry Pi Pico (RP2040). It records a repeatable open/close angular sweep and reports the observed angle range and elapsed sweep time over USB CDC. The aim is comparison between adjustment attempts, not certification or measurement of structural safety.

## Design status

Reference design, not fabricated. Pico board is a module; the design is intended for a wired bench prototype. No PCB is included. Firmware core is portable C and has host tests; the Pico SDK target needs a separately installed Pico SDK/toolchain. Mechanical fixture stiffness, magnet alignment, and angular accuracy require calibration and physical validation.

## Architecture

```text
AS5600 magnetic angle sensor -- I2C0 --> Raspberry Pi Pico RP2040
Run button ------------------- GPIO14 ->
Status LED (with resistor) ---- GPIO15 ->
USB 5 V -> Pico onboard regulator -> 3V3 sensor and pull-ups
USB CDC -> host CSV/JSONL capture
```

A diametrically magnetized AS5600-compatible sensor board is mounted to the fixed cabinet frame; a small diametric magnet is attached to the moving door/hinge fixture. The device samples absolute shaft angle, unwraps the circular reading, and stores the sweep minimum/maximum. It does not infer a standard hinge's torque, sag, or lifetime.

## Hardware

Use a Raspberry Pi Pico (RP2040 module), powered from USB. Sensor and logic are 3.3 V. Connect grounds together. Add 100 nF local decoupling at the sensor board if not already present. Keep I2C wiring short; the Pico's 3.3 V pull-ups are 4.7 kΩ to 3V3 (SDA and SCL). Do not connect sensor I/O to 5 V.

| Signal | Pico pin | RP2040 GPIO | Notes |
|---|---:|---:|---|
| I2C0 SDA | physical 6 | GP4 | AS5600 SDA, 3.3 V |
| I2C0 SCL | physical 7 | GP5 | AS5600 SCL, 3.3 V |
| Run button | physical 19 | GP14 | Button to GND; internal pull-up |
| Status LED | physical 20 | GP15 | LED anode through 1 kΩ to GPIO, cathode GND |
| Sensor VCC | physical 36 | 3V3(OUT) | Sensor board only |
| Ground | physical 8 | GND | Common ground |
| USB | — | — | Power and USB CDC; no external supply |

Pico physical pins refer to the 40-pin Raspberry Pi Pico module; verify orientation from the board silkscreen before wiring. The I2C address is 0x36 (7-bit). AS5600 is a 12-bit sensor; output angle register starts at 0x0E. Confirm exact breakout-board pull-ups before adding external resistors to avoid excessive parallel loading.

## Firmware

Build with Raspberry Pi Pico SDK 2.1.1 and CMake/Ninja (or Make), using an ARM GNU toolchain supported by that SDK:

```sh
export PICO_SDK_PATH=/path/to/pico-sdk
cmake -S firmware -B build -DPICO_BOARD=pico -G Ninja
cmake --build build
```

Copy `build/hinge_index.uf2` to the Pico BOOTSEL drive. Serial output is CSV: `elapsed_ms,angle_deg,range_deg,event`. Missing sensor/I2C errors abort the current run and are reported; the operator can reconnect and retry. A button press starts acquisition; the next press ends it. Angles are relative to the starting position and unwrap across the 0/360-degree boundary.

## BOM

See `hardware/BOM.csv`. Supplier and breakout-board variants are not qualified; verify the specific board supports 3.3 V and exposes SDA, SCL, VCC, and GND.

## Assembly and use

1. Mount the Pico securely and wire the sensor breakout per the pin table.
2. Fix sensor PCB to the stationary frame and center the magnet over its sensing axis on the moving part; maintain the sensor board's specified magnet gap (check its datasheet).
3. Flash firmware and open its USB CDC serial port at 115200 baud.
4. Press the run button at the closed reference position; move the door through one slow sweep; press again to end.
5. Compare range and elapsed time across adjustment attempts under the same fixture and motion.

Do not use the output as a safety inspection or load rating. Avoid pinching and keep the magnet secured. Remove USB power before rewiring. The measurement is only a relative comparator until calibrated against a known-angle reference.

## Files

- `schematic/hinge-index.net.md`: explicit connection/netlist reference (not a native KiCad schematic).
- `firmware/`: Pico SDK application and portable angle-sweep core.
- `hardware/BOM.csv`: component list.
- `docs/assembly.md`, `docs/api.md`: assembly and serial details.
- `scripts/check_bom.py`: standard-library BOM consistency check.
