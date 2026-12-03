# Tread Witness firmware core

Portable C11 conversion/calibration core. This is not a Pico SDK application; platform GPIO, ADC, button debounce, and USB CDC bindings are intentionally outside this library.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
