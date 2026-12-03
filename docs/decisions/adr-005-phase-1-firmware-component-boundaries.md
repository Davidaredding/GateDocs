# ADR-005: Phase 1 Firmware Component Boundaries

- **Status:** Accepted for the initial implementation
- **Date:** 2026-12-03

## Context

The first firmware milestone has validated the ESP-IDF toolchain, physical ESP32-C3 flashing, and an interactive serial REPL. The initial LED demonstration placed peripheral setup, LED behavior, and console command handling together in `main`.

The next goal is a minimum Phase 1 firmware path that reads a physical VL53L0X and characterizes real measurements. The project needs useful component separation without introducing layers that merely forward calls or abstractions that are not yet justified.

## Decision

Use `main` as the application composition root and introduce components around cohesive functional responsibilities.

Initial direction:

- **`main`:** application startup, component initialization, configuration, and wiring dependencies between components.
- **`status_led`:** owns LED hardware configuration and logical on/off/brightness behavior. Board-specific GPIO and electrical polarity remain internal to this component. The physical SuperMini onboard LED mapping must be verified before selecting its configuration.
- **`distance_source`:** exposes a small measurement/status interface. The first implementation uses the physical VL53L0X over I²C. Sensor-library details remain behind this interface.
- **`gate_detection`:** will consume measurements and produce crossing events. It must not depend directly on the VL53L0X driver or on console APIs.

The implementation order is intentionally incremental. Establish I²C and reliable raw VL53L0X measurements before implementing the detection algorithm. A mock distance source may later implement the same interface, but a general mock/scenario framework is not a prerequisite for the first physical sensor read.

Use ESP-IDF's `esp_console` directly for temporary development commands where useful. Do not create a separate component whose only responsibility is to wrap or re-export the ESP-IDF console API.

## Rationale

- Each component has a recognizable responsibility and a public interface.
- The application coordinates components without owning their internal behavior.
- LED hardware details do not leak into command handlers or the application.
- Sensor acquisition can be changed or simulated without rewriting gate detection.
- The detection algorithm can be developed from real measurement evidence.
- Development tooling remains separate from functional firmware behavior.
- The initial design avoids premature generalization.

## Consequences

- Component APIs should remain small until actual use cases require more.
- The physical onboard LED pin and polarity are still open hardware facts.
- The first distance-source interface should expose only the measurement and status information required by Phase 1.
- Detection state transitions and event semantics remain open until sensor characterization.
- Wireless transport is outside this decision and remains deferred to Phase 3.

## Revisit when

- Multiple measurement-source implementations are needed.
- Additional hardware indicators or outputs justify a broader board-I/O abstraction.
- The application composition becomes difficult to manage.
- Real measurement and detection behavior reveal interface requirements not covered by this initial structure.
