# Firmware Architecture Notes

**Status:** Initial principles with a working Console REPL proof of concept.

## Development and test console

The firmware includes an interactive ESP-IDF Console REPL over standard I/O. The initial LED exercise demonstrated command input and device output through the Wokwi serial monitor.

The Console is intended to be a first-class development/test interface. It should support:
- Inspecting firmware and subsystem status.
- Enabling/disabling diagnostic output.
- Selecting a mock measurement source in development builds.
- Injecting deterministic measurement samples and scenario sequences.
- Observing raw measurements, state transitions, and generated events.

The Console is a stimulus and observation interface, not part of the detection algorithm. Command handlers should request actions through subsystem interfaces or queues rather than directly modifying internal detection state.

The initial command pattern uses a root command with subcommands (for example, `led on`, `led off`, and `led duty 35`). Similar command groups may be added for `sensor` and `gate`.

Test-injection commands should be controllable through build configuration and should not be exposed through an unauthenticated wireless interface in a future production system.

## Phase 1 firmware scope

The first gate firmware should be deliberately small:
1. Initialize diagnostics and the Console REPL.
2. Initialize I²C.
3. Initialize the VL53L0X sensor, or a mock distance source when running a simulation/test configuration.
4. Acquire and report distance measurements and sensor status.
5. Keep measurement acquisition separate from the detection algorithm.
6. Add detection state logic only after raw sensor behavior is understood.

## Conceptual layers

- **Console / test interface:** Parses operator commands, requests test scenarios, and reports status.
- **Distance source:** Provides measurements through a common interface; implementations may include the physical VL53L0X and a deterministic mock source.
- **Measurement processing:** Validates samples and applies selected filtering.
- **Event detector:** Converts measurement history into crossing events.
- **Event record:** Captures gate identity, event identity, event type, and timestamp.
- **Transport:** Later phase; carries event records to a controller.

The architecture should preserve this boundary:

> The gate detects and records an event; the communications system transports the event.

It should also preserve separation between the test console, measurement source, and event detector. This allows the same detection logic to be exercised with simulated scenarios and physical sensor readings.

## Not yet decided

- Firmware framework and exact sensor library.
- Pin assignments for the final board.
- Sampling schedule and timing budget.
- Filtering and event-detection algorithm.
- Test scenario format and command details.
- Timestamp source and synchronization scheme.
- Communications stack and topology.
- Persistent storage or event buffering.
- Final microcontroller/module selection.

Do not treat example event fields, console syntax, or architectural sketches as a finalized API.
