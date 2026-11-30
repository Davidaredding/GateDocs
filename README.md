# RC Rally Gate System

A modular, wireless timing-gate system for RC rally racing. Each gate detects vehicle crossings and reports timestamped events to a controller. Development begins with a single USB-powered sensor prototype.

## Current status

**Phase 1 — Validation and early testing.** Initial hardware has been ordered. Expected delivery: Wednesday, December 2, 2026.

Immediate objective: bring up one ESP32-C3 development board with a VL53L0X time-of-flight (ToF) sensor, collect raw distance measurements, and characterize RC vehicle detection.

## Documentation

- [Roadmap](docs/roadmap.md)
- [Project log](docs/project-log.md)
- [Bill of materials](docs/hardware/bom.md)
- [Hardware notes](docs/hardware/hardware-notes.md)
- [Phase 1 test plan](docs/testing/phase-1-test-plan.md)
- [Firmware architecture](docs/firmware/architecture.md)
- [Engineering decisions](docs/decisions/README.md)

## Development principles

1. Validate technical risks in small, observable steps.
2. Avoid prematurely committing to battery, radio, or final PCB designs.
3. Measure before optimizing.
4. Keep sensor event detection independent from event transport.
5. Record decisions, assumptions, test results, and changes here.

This repository begins as the project documentation and engineering record. Firmware source will be added when implementation begins.
