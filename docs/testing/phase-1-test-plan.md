# Phase 1 Test Plan — Sensor Validation

**Goal:** Establish reliable raw sensing and vehicle-crossing detection with one USB-powered ESP32-C3 and one VL53L0X breakout.

## T0 — Hardware inspection
- Photograph and record ESP32-C3 board and sensor breakout.
- Identify board revision, GPIO labels, USB interface, and sensor pin labels.
- Inspect onboard regulator, level-shifting, pull-up, and decoupling components where identifiable.
- Check whether headers are installed; solder if required.
- Confirm breadboard and jumper-wire types.

**Pass condition:** Hardware identity and safe wiring are understood.

## T1 — ESP32 programming and serial
- Install/select a suitable ESP32-C3 board target in the development environment.
- Flash a minimal program.
- Confirm serial output is stable across reset and reconnect.

**Pass condition:** Repeatable firmware upload and serial diagnostics.

## T2 — I²C and sensor communication
- Wire 3.3V, GND, SDA, and SCL after confirming pinout.
- Run an I²C scan or sensor library initialization.
- Record detected address and initialization result.
- Collect a short stable-distance sample.

**Pass condition:** Sensor is consistently detected and returns valid measurements.

## T3 — Baseline characterization

Collect distance measurements with:
- Empty gate / background only.
- Vehicle stationary at several distances and orientations.
- Vehicle moving through intended path.
- Different body colors/materials and surfaces where practical.
- Different sensor angles and heights.

Record sample interval, reported distance, validity/status fields, and conditions. Do not discard invalid readings without recording their frequency.

**Pass condition:** A repeatable signal difference exists between background and relevant vehicle passages, or limitations are documented.

## T4 — Sampling and detection experiments

Vary one parameter at a time:
- Timing/sample interval.
- Sensor ranging configuration and timing budget where library permits.
- Detection threshold.
- Filtering/windowing.
- Hysteresis.
- Minimum event duration and debounce.
- Re-arm condition.

Record false positives, missed crossings, duplicate events, and observed latency.

**Pass condition:** A candidate detector produces one event per crossing and re-arms reliably under tested geometry and speed range.

## T5 — Gate geometry prototype

Experiment with sensor height, angle, lateral placement, gate width, and mounting. The gate structure will be designed and 3D printed by the project owner. Protect electronics and route wires to reduce vehicle impact or snagging.

**Pass condition:** A repeatable physical arrangement is documented.

## Test record template

For each experiment, record:
- Date/time and firmware commit.
- Board and sensor identity.
- Wiring/pin assignment and supply voltage.
- Sensor settings and sample interval.
- Vehicle, speed estimate, trajectory, and distance.
- Gate geometry and sensor orientation.
- Number of trials, detections, misses, duplicates, and false positives.
- Raw log file location.
- Result, interpretation, and next change.

## Important distinction

Raw sensor measurements, detected crossing events, and communications messages are separate layers. Phase 1 validates sensing and event generation only; wireless transport is outside Phase 1 scope.
