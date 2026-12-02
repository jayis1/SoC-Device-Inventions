# Serial API

USB CDC emits one CSV header then one record per sample:

`ms,probe_a_c,probe_b_c,fault_a,fault_b`

`ms` is elapsed milliseconds since startup. Temperatures are signed Celsius values with two decimal places; unavailable readings are `nan`. Fault fields are hexadecimal MAX31855 fault bitfields (0 means no reported fault). The intended cadence is 250 ms. Host tooling must tolerate missing records and `nan` values. No commands are accepted by the portable core.
