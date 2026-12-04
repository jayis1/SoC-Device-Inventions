# Assembly notes

This reference has no PCB. Use a Pico board and a small perfboard for U2/C1; confirm the exact sensor datasheet pin order before applying power. Join grounds and power U2 only from 3V3. Connect its analog output to GP26/ADC0; verify with a meter that it cannot exceed 3.3 V. Connect encoder contacts and mark switch between their GPIOs and ground. Do not mount conductive hardware that can short the Pico underside.

Build a nonmagnetic sled that holds the sensor face parallel to the gasket at an unchanged stand-off. A ruler-based carriage is preferable for repeatability; encoder ticks alone are relative. Sweep away from ferromagnetic objects, repeat each profile at least three times, and label the gasket segment and conditions in host notes. Inspect the physical gasket separately; readings do not establish airtightness or food safety.

Before target integration, check the Pico hardware documentation for GPIO and ADC limits, compile with Pico SDK 2.x, and validate actual sensor output over its supply/temperature range. No physical validation is claimed.
