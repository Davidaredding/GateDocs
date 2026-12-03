# RC Rally Gate System

A modular, wireless timing-gate system for RC rally racing. Each gate detects vehicle crossings and reports timestamped events to a controller. Development begins with a single USB-powered sensor prototype.

## Current status

**Phase 1 — firmware bring-up and sensor validation.**

The ESP-IDF 6.1.1 development environment is working for the ESP32-C3 target. A physical ESP32-C3 SuperMini has been flashed, and an interactive ESP-IDF Console REPL has been verified over the board's native USB Serial/JTAG connection.

The earlier LED PWM exercise also works in Wokwi using an ESP32-C3 DevKitM-1 and an external LED on GPIO4. That simulation does not establish the onboard LED pin or polarity on the physical SuperMini; its LED behavior remains unverified.

**Immediate objective:** establish a small, well-separated firmware foundation, bring up the VL53L0X, and collect raw distance measurements before implementing vehicle-crossing detection.

## Documentation

- [Roadmap](docs/roadmap.md)
- [Project log](docs/project-log.md)
- [Bill of materials](docs/hardware/bom.md)
- [Hardware notes](docs/hardware/hardware-notes.md)
- [Phase 1 test plan](docs/testing/phase-1-test-plan.md)
- [Firmware architecture](docs/firmware/architecture.md)
- [Development setup](docs/firmware/development-setup.md)
- [Engineering decisions](docs/decisions/README.md)

## Development principles

1. Validate technical risks in small, observable steps.
2. Avoid prematurely committing to battery, radio, or final PCB designs.
3. Measure before optimizing.
4. Keep sensor event detection independent from event transport.
5. Give each firmware component a cohesive responsibility and a small public interface.
6. Keep functional components independent of development transports and command-line tooling.
7. Record decisions, assumptions, test results, and changes here.

Firmware source is maintained under `firmware/gate-node`. The repository also serves as the engineering record for the hardware, experiments, and architecture.
