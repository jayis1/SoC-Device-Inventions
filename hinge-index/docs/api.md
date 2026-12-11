# USB serial API

USB CDC serial is initialized by Pico SDK stdio and nominally configured at 115200 baud (USB CDC ignores UART baud negotiation). Output header: `elapsed_ms,angle_deg,range_deg,event`. SAMPLE rows provide milliseconds from start, unwrapped angle relative to the first sample in degrees, observed peak-to-peak angle range in degrees, and `SAMPLE`. A final END row includes elapsed time and empty angle/range fields. Sensor read failure emits `0,,,I2C_ERROR`, aborts the current run, and turns off the status LED. Press the active-low run button to start/stop.

Values are relative and uncalibrated. No network interface or persistent storage is present.
