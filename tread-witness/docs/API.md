# API / firmware core

Header: `firmware/include/tread_witness.h`.

- `tw_voltage_mv(raw)`: returns ideal ADC input millivolts using a nominal 3.3 V reference and 12-bit full scale; returns -1 for raw values above 4095. The RP2040 ADC/reference are not precision-calibrated here.
- `tw_valid_calibration(cal)`: accepts distinct ADC endpoints and distinct millimetre positions within 0–10 mm.
- `tw_depth_mm(raw, cal, &depth)`: linear interpolation or extrapolation from two calibration points; returns false for invalid input. Caller should additionally flag readings outside the calibrated ADC interval as out-of-range rather than presenting extrapolated values as valid.

No wire protocol, persistence format, or Pico peripheral adapter is implemented. An application should debounce the capture switch, emit raw readings alongside calculated values, validate parsed commands and avoid saving a calibration until both points pass validation.
