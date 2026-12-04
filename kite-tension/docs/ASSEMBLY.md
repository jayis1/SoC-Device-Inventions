# Assembly and calibration

1. Verify the specific HX711 module accepts 3.3 V logic and that its bridge excitation matches the load cell.
2. Wire only with USB disconnected. Use the pin netlist and verify Pico pin labels on the board itself.
3. Mount the load cell axially between rated hardware; add strain relief to cables and keep wiring clear of moving kite line.
4. Check for shorts, connect USB, and verify the display/USB output before connecting a load.
5. Calibrate with known weights in a guarded fixture. Compute counts per newton from zero and known load, then verify at multiple increasing and decreasing points.
6. Configure threshold below the lowest rated component's working limit. This software setting does not protect against mechanical failure.

No fabrication drawing or validated KiCad schematic is provided yet. Mechanical mounting is user-designed and requires independent review.
