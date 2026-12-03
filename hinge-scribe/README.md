# Hinge Scribe

Offline cabinet-hinge opening-cycle and dwell logger. A small magnet on the moving leaf passes an A3144 Hall switch at the frame; a Raspberry Pi Pico (RP2040) timestamps transitions and exports CSV over USB CDC. It helps compare usage and locate intermittent sticking without connecting to mains or a network. This is distinct from Hinge Cycle (angle tracking), Hinge Witness (alignment snapshots), and Latch Ledger (magnetic latch cycles): Hinge Scribe measures open/close dwell and cycle intervals from one fixed threshold.

Status: reference design; firmware core host-buildable, not yet integrated with Pico SDK, calibrated, fabricated, or physically validated.

## Hardware

Block: USB 5 V → Pico VSYS (on-board regulation) → 3V3 Hall switch; GPIO interrupt → monotonic timestamp/event ring → USB CDC CSV. One magnet is fixed to the door; sensor is fixed to frame. Keep sensor and magnet alignment adjustable. No battery, charger, radio, actuator, or hazardous voltage. USB provides power and data. Pico's GPIO is 3.3 V only; never connect the signal to 5 V.

Pin map (Pico board): GP2 Hall output (active-low, external 10 kΩ pull-up to 3V3), GP15 user mark button to GND with internal pull-up, GP25 onboard LED, USB D+/D− to host. Hall input is debounced in firmware; sensor output open-collector. The A3144 package pinout varies by manufacturer: verify the exact purchased part before assembly.

The Schmitt Hall sensor should be powered at 3.3 V; if the selected variant's data sheet specifies a higher minimum supply, use a 3.3-V-compatible low-power Hall switch instead. Do not populate an incompatible part. Local decoupling 100 nF at sensor. This is a wiring reference, not a PCB-ready schematic.

## BOM

See hardware/BOM.csv. All sensor/magnet geometry and pull-up values require bench confirmation. Pico is a module; use its official board pinout and connector orientation.

## Build and use

Build the portable core with `cmake -S firmware -B build && cmake --build build && ctest --test-dir build`. This checks transition/dwell logic on the host only; it is not a Pico firmware image. For target integration, use Raspberry Pi Pico SDK 2.x and implement the documented adapter in docs/API.md, then flash via BOOTSEL. Mount sensor so door-closed state is stable; record several manual cycles and export raw event CSV. Button marks a human-observed event. Events are local; no cloud or personal data collection.

## Limitations

Hall threshold depends on magnet, gap, steel hardware, temperature, and mounting. No accuracy or service-life claim is made. Brownout/restart loses RAM events; export periodically. Sensor disconnection is reported only as absence of transitions, not diagnosed. Use away from pinch points; this logger does not control the door. No KiCad native schematic or PCB is supplied: see schematic/netlist.md. Validate the selected sensor datasheet, polarity, and mechanical fixture before build.

## License and authorship

MIT. Invented and maintained by [jayis1](https://github.com/jayis1).
