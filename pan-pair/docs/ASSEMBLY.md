# Assembly and safe use

1. Use a Raspberry Pi Pico module and two MAX31855KASA+ boards or a custom carrier wired exactly as `../schematic/netlist.md`.
2. With USB disconnected, install 100 nF bypass capacitors at converter VCC/GND. Check continuity for shorts before powering.
3. Connect polarized K-type probes; verify polarity and probe sheath ratings from their datasheets. No mains or powered-appliance contact.
4. Connect USB only after inspection. The design has no mains-side connection; use an isolated USB supply and keep electronics away from hot cookware.
5. Record a room-temperature comparison and verify both channels against a calibrated reference before interpreting results.
6. Keep the setup attended. This prototype does not control heat, certify food temperatures, or provide a safety alarm.

No fabrication-ready PCB, thermal calibration, isolation certification, or physical test is provided.
