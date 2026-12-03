# Assembly and bring-up

1. Use a Raspberry Pi Pico board and verify the purchased Hall switch supports 3.3 V operation and its exact pinout; reject unsuitable A3144 variants.
2. Wire GP2 with a 10 kΩ pull-up to 3V3, decouple sensor supply with 100 nF, and connect ground. Keep GPIO below 3.3 V.
3. Mount sensor and magnet on frame/door with adjustable gap. Keep them clear of hinges and pinch zones. Verify stable open/closed readings before attaching permanently.
4. The CMake project is a host-side logic test, not a Pico image: build and run `cmake -S firmware -B build && cmake --build build && ctest --test-dir build`.
5. Target integration is pending: apply docs/API.md adapter using Pico SDK 2.x; flash UF2 via BOOTSEL only after validating wiring. Record several cycles and compare raw transitions against observed door motion.

No measurement accuracy, lifetime, or environmental rating is established. This is a logging aid, not a safety interlock.
