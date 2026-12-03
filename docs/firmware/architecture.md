# Firmware Architecture Notes

**Status:** Initial Phase 1 component boundaries agreed; implementation is in progress.

## Goals

Build the smallest useful firmware that can acquire distance measurements, characterize the physical sensor, and eventually detect vehicle crossings. Keep components independently understandable and testable without introducing abstractions that do not yet solve a real problem.

## Initial component boundaries

### `main` — application composition root

The `main` component owns application startup and composition:
- Initialize the required components.
- Supply configuration and dependencies.
- Connect subsystem interfaces.
- Start the Phase 1 acquisition workflow.

It should not own peripheral-driver implementation, sensor algorithms, or LED hardware details.

### `status_led` — LED control

A dedicated component owns LED hardware configuration and behavior, including:
- GPIO/LEDC initialization.
- Logical on/off/brightness API.
- Board-specific pin and electrical polarity.

Callers should request logical LED behavior; they should not know whether the physical LED is active-high or active-low. The physical SuperMini onboard LED mapping is not yet verified, so no GPIO or polarity should be treated as confirmed. The earlier Wokwi GPIO4 circuit was an external LED on a DevKitM-1 simulation board.

### `distance_source` — measurement acquisition

A small public interface provides distance measurements and source status to the rest of the application.

The first implementation will use the physical VL53L0X over I²C. Keep sensor-specific driver details behind the distance-source boundary so the detection logic does not depend on a particular sensor library or transport.

A mock source may later implement the same interface for deterministic tests, but a generalized mock/scenario framework is not required before the physical sensor path is working.

### `gate_detection` — crossing detection

A separate component will consume distance measurements and convert measurement history into crossing events.

It must not depend on ESP-IDF console APIs or on the VL53L0X driver directly. Its algorithm, thresholds, filtering, hysteresis, debounce, and re-arm behavior should be based on observed sensor data, not assumptions made before characterization.

Do not implement this component prematurely; first establish reliable raw acquisition and characterize real vehicle passages.

### Communications — later phase

Wireless event transport is outside the Phase 1 implementation. Preserve the boundary:

> The gate detects and records an event; the communications system transports the event.

## Development interface and command binding

The ESP-IDF Console REPL has been demonstrated in Wokwi and on the physical ESP32-C3 SuperMini. The physical board's primary standard-I/O console is configured for USB Serial/JTAG.

For the minimum Phase 1 implementation, use ESP-IDF's `esp_console` directly where a temporary interactive command is useful. Do not maintain a separate component whose only responsibility is to forward calls to ESP-IDF's console API.

A more substantial **Command Binding Framework** is a promising future development facility and is documented in [ADR-006](../decisions/adr-006-command-binding-framework.md). The design direction is:
- Explicit opt-in command bindings; no automatic discovery initially.
- A binding descriptor associates command metadata with a target function.
- Generated adapters convert CLI arguments to the function's native argument types and validate them.
- Optional context capture can approximate partial application/closures in C.
- Generic group/subcommand routing avoids hand-written per-subsystem dispatch blocks.
- Functional APIs remain ordinary APIs and do not depend on the console or become wrapped for normal application calls.
- ESP-IDF Console is the initial transport, not part of the functional subsystem APIs.

Implementation is deferred until the sensor acquisition path is established. The framework should provide meaningful binding, routing, and invocation capabilities rather than merely wrapping `esp_console`.

## Measurement and event flow

The intended data flow is:

```text
VL53L0X driver
      |
      v
distance_source
      |
      v
measurement consumer / gate_detection
      |
      v
crossing event
      |
      v
future event transport
```

The command-line interface is a separate control/diagnostic path. It may request operations through public component APIs, but it should not reach into private state or become part of the detection algorithm.

## Phase 1 implementation order

1. Establish the project/component skeleton and repeatable build/flash/monitor workflow.
2. Implement and verify the `status_led` component only to the extent useful for board diagnostics; verify its physical output separately from Wokwi.
3. Implement I²C and the VL53L0X-backed `distance_source`.
4. Report raw measurements and sensor status; record sampling behavior and invalid readings.
5. Characterize vehicle passages and background readings.
6. Implement `gate_detection` against the measurement interface and validate crossing/re-arm behavior.
7. Add a mock source or richer test tooling only where it materially improves repeatability.

## Design constraints

- Keep public component interfaces small and purposeful.
- Functional components must not depend on development-console implementation details.
- Avoid adding a component solely to re-export another component's API.
- Avoid prematurely generalizing the mock source, command framework, or detection algorithm.
- Do not couple the gate-detection algorithm to a specific sensor driver or communications protocol.

## Not yet decided

- Exact GPIO assignments for the VL53L0X I²C bus.
- Exact physical onboard LED pin and polarity on the SuperMini.
- Sensor library and version.
- Measurement structure and error/status semantics.
- Sampling schedule and timing budget.
- Filtering and crossing-detection algorithm.
- Timestamp source and synchronization scheme.
- Communications stack and topology.
- Persistent storage or event buffering.
