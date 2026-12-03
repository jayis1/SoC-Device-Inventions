# Assembly and bring-up

1. Keep USB disconnected. Verify Pico module pin numbering against Raspberry Pi's official Pico documentation and connector orientation against the selected carrier.
2. Mount a spring-return probe with a positive mechanical stop. Couple it to a linear-taper 10 kΩ potentiometer over no more than the pot's specified electrical travel; do not bottom either end.
3. Wire 3V3, GP26/ADC0, and GND to the potentiometer; GP15 to a normally-open button to GND; GP14 through 1 kΩ to the LED and then GND. Place 100 nF between sensor 3V3 and GND. Never apply 5 V to a GPIO.
4. Before connecting the Pico, check continuity for shorts and confirm the pot wiper stays within ground and 3V3 over full travel. Then connect USB and inspect ADC counts through a bring-up adapter.
5. Calibrate at two known probe positions using an independent gauge, exercise the capture button repeatedly, and compare repeatability at multiple tire positions. Preserve raw counts and reference points.

This assembly guide is for a prototype carrier/breadboard; no PCB or native KiCad schematic is supplied. Mechanical return force, contact footprint, temperature drift, pot wear, and fixture seating require testing. Do not use the output as a roadworthiness decision.
