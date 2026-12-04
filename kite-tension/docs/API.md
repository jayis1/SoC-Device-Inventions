# USB CDC record API

The planned target application emits one JSON object per line:

`{"ms":<uint32 uptime ms>,"force_n":<number>,"peak_n":<number>,"state":"OK|WARN|FAULT"}`

`WARN` means measured force is at or above configured `limit_n`. `FAULT` means the HX711 read timed out, sample is non-finite/out of range, or calibration is invalid. The current repository includes only the portable measurement core; the USB CDC adapter and JSON encoder are not implemented. Consumers should discard malformed or missing records and must not interpret silence as zero load.
