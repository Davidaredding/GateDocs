# ADR-001: Phase 1 Development Platform

- **Status:** Accepted for Phase 1 experimentation; not final production selection
- **Date:** 2026-11-30

## Context

The project needs an inexpensive, accessible ESP32 development platform to validate VL53L0X sensor acquisition and vehicle-crossing detection. The eventual target was initially expected to be a low-end ESP32 variant, but final hardware selection is deferred.

## Decision

Use the ordered ESP32-C3 Supermini development boards for Phase 1.

## Rationale

- The boards are already ordered and offer a practical development platform.
- Initial work focuses on I²C, sensor acquisition, measurement logging, and detection logic.
- These software concepts should be portable, but board-specific pins, peripherals, radio behavior, and power characteristics must be revalidated on the eventual target.

## Consequences and revisit conditions

- Confirm exact board variant, pinout, USB interface, and regulator implementation on receipt.
- Do not assume the selected board is the final gate controller.
- Revisit the final MCU/module choice before communications and production hardware work.
