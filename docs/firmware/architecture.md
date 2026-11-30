# Firmware Architecture Notes

**Status:** Initial principles; implementation details are not yet selected.

## Phase 1 firmware scope

The first firmware should be deliberately small:
1. Initialize serial diagnostics.
2. Initialize I²C.
3. Initialize the VL53L0X sensor.
4. Sample and report distance and sensor status.
5. Keep measurement acquisition separate from any later detection algorithm.

Once raw behavior is understood, add a detection state machine with thresholding, filtering, debounce, and re-arm logic.

## Conceptual layers

- **Sensor interface:** Owns sensor initialization, configuration, and measurements.
- **Measurement processing:** Validates samples and applies any chosen filtering.
- **Event detector:** Converts measurement history into crossing events.
- **Event record:** Captures gate identity, event identity, event type, and timestamp.
- **Transport:** Later phase; carries event records to a controller.

The architecture should preserve this boundary:

> The gate detects and records an event; the communications system transports the event.

This permits local sensing behavior to be tested independently of radio protocol choices.

## Not yet decided

- Firmware framework and exact sensor library.
- Pin assignments.
- Sampling schedule and timing budget.
- Filtering and event-detection algorithm.
- Timestamp source and synchronization scheme.
- Communications stack and topology.
- Persistent storage or event buffering.
- Final microcontroller/module selection.

Do not treat example event fields or architectural sketches as a finalized API.
