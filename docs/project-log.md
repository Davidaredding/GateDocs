# Project Log

Chronological record of progress, observations, and completed work. Add entries as experiments occur; distinguish measured results from assumptions and plans.

## 2026-12-03 — Physical ESP32-C3 bring-up and architecture reset

### Completed

- Successfully built and flashed the ESP32-C3 firmware using ESP-IDF 6.1.1.
- Verified that the physical ESP32-C3 SuperMini runs the application and presents an interactive ESP-IDF Console REPL.
- Configured the primary standard-I/O console through Menuconfig at **Component config → ESP-STDIO → Channel for console output → USB Serial/JTAG Controller**.
- Confirmed bidirectional REPL operation over the board's native USB Serial/JTAG connection.
- Resolved two local project/build setup issues:
  - Renamed the workspace path from `RC Gates` to `rc_gates`; generated build configuration retained the old absolute path until a full clean.
  - Moved local components to be siblings of `main` under the project-level `components/` directory, where ESP-IDF discovers them.

### LED observations

- The LEDC PWM exercise was verified in Wokwi using an ESP32-C3 DevKitM-1 and an external LED on GPIO4.
- The physical ESP32-C3 SuperMini's onboard LED has not been verified. Its GPIO connection and active polarity should not be assumed from the Wokwi DevKitM-1 circuit or from generic SuperMini board descriptions.
- GPIO8/active-low was discussed as a common SuperMini configuration, but the exact board's assembly and LED behavior remain unconfirmed. Do not bake that assumption into the firmware.
- LED control should move into its own component, with board-specific pin and polarity details encapsulated there once verified.

### Architecture direction

- Keep `main` as a composition root, not a home for peripheral drivers or subsystem logic.
- Separate LED control, distance acquisition, and gate detection into components with cohesive responsibilities and public interfaces.
- Start with physical VL53L0X acquisition and raw measurements. Add crossing detection after the sensor behavior is characterized.
- Keep the ESP-IDF Console REPL available as a development tool, but defer a thin `dev_console` wrapper.
- A **Command Binding Framework** was identified as a more substantial future development facility: explicit command bindings, generated typed adapters, argument validation, optional captured context, and generic command-group routing. The design direction is captured in ADR-006; implementation is deferred until the minimum sensor path is working.

### Next milestone

Establish the minimum firmware structure, then initialize the VL53L0X over I²C and report raw distance measurements with sensor status. Keep acquisition separate from detection logic.

## 2026-12-01 — LED PWM and interactive Console REPL working in Wokwi

### Completed

- Replaced the basic blink loop with LEDC PWM output on GPIO4.
- Configured 5 kHz PWM with 10-bit duty resolution.
- Added an ESP-IDF Console REPL over standard I/O.
- Registered an `led` command with `on`, `off`, `duty <0-100>`, and `status` subcommands.
- Verified command input and device output in the Wokwi serial monitor.
- Confirmed that the simulated external LED can be switched on/off and its duty cycle adjusted interactively.

### Significance

The exercise validated LEDC PWM setup and an interactive serial development interface in simulation. GPIO4 is the external LED pin in the Wokwi ESP32-C3 DevKitM-1 diagram; it is not a confirmed pin for the physical SuperMini onboard LED.

### Next milestone at the time

Move from the LED demonstration to the gate firmware skeleton and begin sensor acquisition.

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

### Current development setup at the time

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

The cart snapshot displayed Wednesday, December 2, 2026 for the cable and sensors, and a Tuesday, December 1, 2026 delivery window for the ESP32 boards and breadboard kit. The user later confirmed the hardware was in hand.

### Initial electrical approach

- Use USB power for Phase 1.
- Power the sensor from the ESP32-C3 board's 3.3V rail, subject to confirming the exact breakout pinout and circuitry.
- Connect sensor over I²C.
- Do not add a separate regulator, resistors, or capacitors initially. Inspect the actual breakout for onboard I²C pull-ups and decoupling; add components only if the circuit or measurements warrant it.

### Open questions

- Confirm exact ESP32-C3 board pinout and available GPIOs.
- Inspect generic VL53L0X breakout for regulator, level shifting, pull-ups, and header installation.
- Confirm whether headers need soldering.
- Determine sensor sampling behavior and useful distance/noise characteristics for actual RC vehicles and gate geometry.
- Establish reliable crossing detection and re-arm behavior.

### Next milestone at the time

1. Inspect boards and solder headers if necessary.
2. Identify the ESP32-C3 USB interface and flash a minimal test program.
3. Wire the VL53L0X to 3.3V, GND, SDA, and SCL after checking board labels/pinout.
4. Verify I²C device detection.
5. Log raw distance readings with no detection logic initially.
6. Record test conditions, sampling configuration, and observed readings.
