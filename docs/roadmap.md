# Project Roadmap

**Status:** Working baseline, version 0.2  
**Last updated:** December 3, 2026

## Project concept

Build a modular timing-gate system for RC rally racing. Individual gate nodes detect vehicles crossing a sensor plane and report events to a controller. The architecture should support multiple gates and be extensible to section timing, speed traps, and future race features.

The initial prototype is one gate. The first multi-gate milestone is two gates; the planned speed-trap prototype uses three gates (start, checkpoint, finish).

## Development approach

Phases isolate technical risk and may overlap or iterate as test results warrant. Exit criteria describe evidence needed before treating a phase as complete; they do not imply later design choices are already fixed.

## Phase 1 — Validation, coding, and early testing

**Configuration:** One gate, USB powered.

### Current progress

- ESP-IDF 6.1.1 environment configured for the ESP32-C3 target.
- Physical ESP32-C3 SuperMini successfully flashed.
- Interactive ESP-IDF Console REPL verified over native USB Serial/JTAG.
- LED PWM and REPL behavior previously verified in Wokwi using an ESP32-C3 DevKitM-1 with an external GPIO4 LED.
- Physical SuperMini onboard LED pin, wiring, and polarity are not yet confirmed.
- VL53L0X acquisition and raw measurement characterization remain the next core hardware milestones.

### Hardware

- ESP32-C3 development board.
- VL53L0X ToF sensor breakout.
- Breadboard and jumper wires.
- USB data/power cable and known-good USB source.
- Optional breadboard power supply is not currently required.

### Firmware and experiments

- Establish a small firmware skeleton with good component separation.
- Keep `main` as the application composition root; it should initialize components and connect their public interfaces.
- Keep LED control in a dedicated component rather than in `main` or a console implementation.
- Introduce a distance-source interface with the physical VL53L0X as the first implementation.
- Collect continuous raw distance readings and report sensor status.
- Characterize signal quality, sampling behavior, and target geometry before implementing crossing detection.
- Add a separate gate-detection component when the measurement behavior is understood.
- Use the ESP-IDF Console REPL as a practical development interface. Defer a generalized command-binding framework until the core sensor path is working.

The initial component direction is recorded in [ADR-005](decisions/adr-005-phase-1-firmware-component-boundaries.md). The deferred command-binding design is recorded in [ADR-006](decisions/adr-006-command-binding-framework.md).

### Physical gate

- Gate structure will be designed and 3D printed by the project owner.
- Explore sensor height, angle, placement, gate width, mounting, electronics location, wiring, and impact protection.

### Exit criteria

- Sensor communicates reliably and produces usable measurements.
- Vehicle passages can be detected at expected speeds and geometry.
- Detection produces one event per crossing, not repeated triggers.
- System re-arms predictably after a crossing.
- Sensor placement and gate geometry are understood well enough for a physical prototype.

## Phase 2 — Power distribution and management

**Configuration:** One self-contained, battery-powered gate.

Candidate direction:
- 2S lithium-ion battery pack using 18650 cells; capacity and exact configuration TBD.
- Buck converter to generate the required regulated rail.
- Appropriate local decoupling and bulk capacitance, based on measurements.
- Power switch and battery retention.
- Optional battery-voltage monitoring.
- Evaluate removable cells/pack, swapping, charging, and whether charging belongs in the gate.

Measure the actual load profile before choosing battery capacity or final regulator hardware. Consider radio transmit peaks as well as average consumption.

### Exit criteria

- Gate runs from its battery without unstable behavior or resets.
- Runtime is measured under representative operation.
- Charging or pack-swapping procedure is practical.
- Power hardware fits the self-contained gate concept.

## Phase 3 — Communications and two-gate operation

**Configuration:** Two battery-powered gates and a PC/laptop controller.

The communications architecture is intentionally undecided. Evaluate direct-to-controller links, gate-to-gate forwarding, Wi-Fi infrastructure, ESP-NOW, a custom protocol, or a hybrid. A mesh is a candidate, not a requirement.

Software concerns:
- Gate identity and configuration.
- Message/event format.
- Initialization and discovery.
- Event transmission and reception.
- Acknowledgement/retry strategy where appropriate.
- Duplicate detection and lost-message reporting.
- Gate/controller health and status.

**Architectural principle:** The gate detects and records an event; the communications system transports the event.

A conceptual event may include `gate_id`, `event_id`, timestamp, `event_type`, and battery voltage (`battery_mv`). This schema is illustrative, not finalized.

### Exit criteria

- Two gates operate independently and communicate with the controller.
- Events carry the correct gate identity.
- Duplicate messages are handled safely.
- Interruptions can be detected and recovery behavior is understood.
- Section timing can be calculated.
- Communication range and reliability are adequate in field testing.

## Phase 4 — Three-gate system and speed traps

**Configuration:** Three gates, provisionally start/checkpoint/finish.

Gate roles should be configurable rather than permanently hard-coded. Implement and test section timing, start/finish timing, speed-trap entry/exit events, event ordering, race/session management, gate synchronization strategy, and error handling. Field test with multiple vehicles and users.

Speed is calculated from known trap distance and elapsed time: `v = d / t`.

Engineering topics include timestamp accuracy, clock drift and synchronization, sensor latency and trigger repeatability, distance measurement, vehicle trajectory, and the tradeoff between gate-local and controller timestamps.

### Exit criteria

- Three gates operate concurrently.
- Gate IDs and roles/configuration work.
- Section and speed-trap timing are repeatable.
- Time synchronization is adequate for intended use.
- Multiple vehicles/users and outdoor conditions have been tested.

## Future design consideration — Gate impact/collision detection

The physical gate or arch placed on/along the track may inevitably be struck by an RC vehicle. The design should eventually consider both physical impact tolerance and whether impacts, displacement, or a knocked-over gate should be detected and reported.

This is a recognized future requirement, **not a Phase 1 implementation task**. The sensing method, mechanical design, event semantics, and recovery behavior remain open. Any eventual impact indication should be distinguishable from a normal vehicle-crossing/timing event.

## Phase 5 and beyond — Expansion

Potential future features, not current commitments:
- Local web interface or phone-based configuration and monitoring.
- OLED gate displays.
- Real-time anonymous statistics.
- Local Wi-Fi access without requiring internet connectivity.
- More gates and larger courses.
- Race history, leaderboards, and configurable race formats.
- Diagnostics, battery telemetry, and OTA firmware updates.
- Data export or cloud features if useful.
- Multi-racer support, health monitoring, and automatic discovery.
- Impact/collision reporting for gates or track-side structures, after the physical design and detection requirements are better understood.

## Phase summary

| Phase | Focus | Prototype |
|---|---|---|
| 1 | Sensor validation and detection | One USB-powered gate |
| 2 | Power system | One battery-powered gate |
| 3 | Communications | Two gates and controller |
| 4 | Multi-gate timing | Three-gate speed trap |
| 5+ | Expansion and user features | Configurable N-gate system |

## Immediate focus

Build the minimum Phase 1 vertical slice with clear component boundaries. Bring up the VL53L0X, expose raw measurements through a small distance-source interface, and record actual sensor behavior. Do not implement the detection algorithm, mock framework, battery system, radio network, or custom PCB ahead of the evidence needed to justify them.
