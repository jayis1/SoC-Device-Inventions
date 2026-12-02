# Pan Pair

USB-powered comparative cookware thermal-response logger. Two grounded K-type probes attach to separate pan surfaces; the Pico samples MAX31855 thermocouple converters and emits timestamped CSV over USB CDC. It helps compare warm-up, recovery, and spatial uniformity in supervised, low-temperature kitchen or workshop experiments. It is not a food-safety thermometer or a cooking control.

## Novelty

The inventory includes environmental, process, and instrument temperature monitors, but no paired comparative cookware-response logger. Pan Pair's purpose is side-by-side thermal lag and recovery comparison, with no heating actuator or mains connection.

## Architecture

USB 5 V powers Raspberry Pi Pico (RP2040) development board; its onboard regulator supplies 3V3. Two MAX31855KASA+ converters read grounded K-type probes. SPI0 is shared; each converter has a separate active-low chip select. Firmware reports raw temperatures and sensor fault flags every 250 ms over USB CDC. Disconnect USB before wiring. Do not connect a probe to a powered appliance, mains chassis, or live electrical conductor.

Block diagram:

`K probe A -> MAX31855 A --CS_A--+`
`K probe B -> MAX31855 B --CS_B--+-> Pico RP2040 -> USB CDC CSV`
`USB 5V -> Pico onboard 3V3 regulator -> converters`

| Signal | Pico pin | GPIO | Connection |
|---|---:|---:|---|
| SPI SCK | 24 | GP18 | Both MAX31855 CLK |
| SPI MISO | 21 | GP16 | Both MAX31855 DO |
| CS A | 22 | GP17 | Converter A CS |
| CS B | 20 | GP15 | Converter B CS |
| GND | 18/23 | — | Common ground |
| 3V3 | 36 | — | Converter VCC; 100 nF decoupling each |

The MAX31855 is read-only; MOSI is unused. Each converter is 3.3 V compatible. Use insulated, grounded-bead probes and keep electronics away from hot surfaces; probe sheath temperature limits depend on the selected probe. No battery, charging circuit, wireless radio, relay, or heater is included.

## Build

The firmware uses the Raspberry Pi Pico SDK (CMake, SDK 2.x recommended), target `pico`. Set `PICO_SDK_PATH`, then run `cmake -S firmware -B build -DPICO_BOARD=pico`, `cmake --build build`. Flash `build/pan_pair.uf2` by holding BOOTSEL while connecting the Pico. The firmware reads each MAX31855 frame over SPI0 and emits USB CDC CSV at 4 Hz. The portable decode/format core has host tests in `firmware/tests/test_pan_pair.c`; no SDK-backed target build or physical test is claimed.

## Files

- `schematic/netlist.md`: complete connector-level wiring/netlist reference (not a KiCad capture).
- `hardware/BOM.csv`: parts and quantities.
- `firmware/`: portable C core, host tests, CMake target scaffold.
- `docs/ASSEMBLY.md`, `docs/API.md`: assembly and CSV interface.
- `scripts/compare.py`: host-side CSV summary.

## Validation status

Reference design only. Host core tests and helper syntax are the intended checks; no physical hardware, calibration, target firmware build, or KiCad/ERC validation is claimed. Before use, confirm probe isolation/grounding, temperature range, polarity, and comparator readings against a traceable reference. Keep all experiments attended.

## License

MIT. Invented and maintained by [jayis1](https://github.com/jayis1).
