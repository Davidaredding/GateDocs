# Project Log

Chronological record of progress, observations, and completed work. Add entries as experiments occur; distinguish measured results from assumptions and plans.

## 2026-12-01 — LED PWM and interactive Console REPL working in Wokwi

### Completed
- Replaced the basic blink loop with LEDC PWM output on GPIO4.
- Configured 5 kHz PWM with 10-bit duty resolution.
- Added an ESP-IDF Console REPL over standard I/O.
- Registered an `led` command with `on`, `off`, `duty <0-100>`, and `status` subcommands.
- Verified command input and device output in the Wokwi serial monitor.
- Confirmed that the LED can be switched on/off and its duty cycle adjusted interactively.

### Significance
The project now has a bidirectional, host-driven test interface. This is intended to become a reusable development facility for injecting sensor scenarios and observing firmware behavior, not merely an LED demonstration.

### Next milestone
Keep the Console REPL pattern, replace the LED demo with the gate firmware skeleton, and introduce a mock distance source plus controlled test scenarios. Use those scenarios to exercise detection behavior before integrating the physical VL53L0X driver.

## 2026-12-01 — First ESP-IDF build and Wokwi simulation

### Completed
- Installed ESP-IDF 6.1.1 using the ESP-IDF Installation Manager.
- Created the native ESP-IDF `gate-node` project targeting `esp32c3` from Espressif's blink example.
- Configured the example through Menuconfig: GPIO LED mode, GPIO4, 500 ms blink period.
- Successfully built the project.
- Added Wokwi project configuration and an ESP32-C3 DevKitM-1 simulation diagram.
- Successfully ran the compiled ESP-IDF firmware in Wokwi, blinking an external red LED through a 220-ohm series resistor on GPIO4.

### Significance
The same native ESP-IDF build output runs in the Wokwi simulation; no separate Arduino sketch or simulator-specific application implementation was needed.

### Current development setup
- ESP-IDF 6.1.1
- VS Code with Espressif ESP-IDF and Wokwi extensions
- ESP32-C3 target
- Wokwi external LED circuit on GPIO4
- Project source located under `firmware/gate-node`

## 2026-12-01 — Impact/collision consideration captured

Raised a future requirement to account for inevitable RC vehicle impacts with the gate/arch or other structure placed on/along the track.

The eventual design may need to tolerate impacts and potentially detect/report an impact, displacement, or toppled structure. This should be distinguishable from a normal vehicle-crossing timing event.

No implementation approach or sensor has been selected. This is recorded for future mechanical and system design, not added to the Phase 1 work scope.

## 2026-11-30 — Project kickoff and Phase 1 procurement

### Progress
- Established phased roadmap from single-gate validation through multi-gate speed-trap operation.
- Created the initial GitHub documentation repository.
- Ordered initial Phase 1 hardware.

### Ordered hardware
- Three ESP32-C3 development boards (Teyleten Robot ESP32-C3 Supermini listing).
- Five VL53L0X ToF sensor breakout modules (Qoroos GY-VL53L0XV2 listing).
- Breadboard and jumper-wire kit (four breadboards).
- One USB-C cable rated for USB4/Thunderbolt 4 data and power.

The cart snapshot displayed Wednesday, December 2, 2026 for the cable and sensors, and a Tuesday, December 1, 2026 delivery window for the ESP32 boards and breadboard kit. The user reports the placed order should arrive Wednesday, December 2. Treat the carrier/order tracking as authoritative for final delivery.

### Initial electrical approach
- Use USB power for Phase 1.
- Power the sensor from the ESP32-C3 board's 3.3V rail, subject to confirming the exact breakout pinout and circuitry when received.
- Connect sensor over I²C.
- Do not add a separate regulator, resistors, or capacitors initially. Inspect the actual breakout for onboard I²C pull-ups and decoupling; add components only if the circuit or measurements warrant them.

### Open questions
- Confirm exact ESP32-C3 board pinout and available GPIOs.
- Inspect generic VL53L0X breakout for regulator, level shifting, pull-ups, and header installation.
- Confirm whether headers need soldering.
- Determine sensor sampling behavior and useful distance/noise characteristics for actual RC vehicles and gate geometry.
- Establish reliable crossing detection and re-arm behavior.

### Next milestone
1. Inspect boards and solder headers if necessary.
2. Identify the ESP32-C3 USB interface and flash a minimal test program.
3. Wire the VL53L0X to 3.3V, GND, SDA, and SCL after checking board labels/pinout.
4. Verify I²C device detection.
5. Log raw distance readings with no detection logic initially.
6. Record test conditions, sampling configuration, and observed readings.
