# Assembly and calibration

1. Plug a Raspberry Pi Pico into a USB host using a data-capable cable. Do not connect any external supply.
2. Wire the 100 kΩ divider from 3V3 to SENSE (GP26/ADC0). Connect one electrode comb terminal to SENSE and the other to GND; install 100 nF from SENSE to GND.
3. Connect the powered DS18B20 probe to 3V3, GND, and GP16; fit the 4.7 kΩ pull-up from GP16 to 3V3. Confirm probe polarity from its manufacturer documentation before powering.
4. Insulate solder joints and attach the comb face to glass with a removable nonconductive pad. Prevent any conductive path to metal window frames.
5. Integrate the portable C core with Pico SDK ADC, 1-Wire, and USB CDC drivers. Sample GP26 at 1 Hz (12-bit ADC); convert temperature to centi-degrees C and pass probe validity to `cc_sample`.
6. Record dry counts, then damp the comb with a drop of water and record wet counts. Configure `CC_WET_ADC` below dry counts and `CC_DRY_ADC` above wet counts; if the ranges overlap, reject that installation rather than reporting unreliable events. Keep hysteresis wide enough to span observed noise.
7. Test a dry→wet→dry cycle and disconnected probe; expect wet, dry, and probe_error records. Keep electronics and USB connector dry.

This reference is not a certified moisture alarm or building-safety product. It has not been electrically validated or physically tested.
