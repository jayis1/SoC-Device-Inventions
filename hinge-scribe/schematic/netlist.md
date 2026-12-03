Reference wiring only; not a native KiCad schematic or fabrication netlist.

Pico GP2 <- Hall OUT (open collector, pull-up 10 kΩ to Pico 3V3)
Hall VCC -> Pico 3V3; Hall GND -> common GND; C1 100 nF VCC-to-GND at sensor.
Pico GP15 <- momentary mark switch -> GND (internal pull-up enabled).
Pico USB connector -> host for power and USB CDC. Do not feed external 5 V to GPIO.

Choose a Hall switch whose datasheet permits 3.3 V operation and confirm package pinout before wiring; A3144 compatible clones vary. Place sensor and small permanent magnet on opposite door/frame surfaces with adjustable gap. Add strain relief; keep wiring short. A native schematic, PCB layout, ERC, and physical validation remain outstanding.
