# Hardware Notes

**Status:** Phase 1 board bring-up complete; sensor wiring and breakout inspection remain to be recorded.

## Phase 1 topology

One ESP32-C3 development board and one VL53L0X ToF breakout on a solderless breadboard, powered by USB.

### Development board and USB

The physical development board in use is an ESP32-C3 SuperMini from the ordered Teyleten Robot listing. The firmware target is `esp32c3`.

The board has been flashed and an interactive ESP-IDF Console REPL has been verified over the native USB Serial/JTAG interface. The primary console output channel is configured as USB Serial/JTAG in ESP-IDF Menuconfig:

`Component config → ESP-STDIO → Channel for console output → USB Serial/JTAG Controller`

Do not infer GPIO assignments from another ESP32-C3 board variant. Confirm the actual board labels/pinout before wiring the sensor or assigning peripheral pins.

### Onboard LED — unverified

The Wokwi exercise used an ESP32-C3 DevKitM-1 with a separate external LED on GPIO4. This is a simulator circuit, not evidence of the physical SuperMini onboard LED connection.

GPIO8 and active-low operation are common in some ESP32-C3 SuperMini designs, but the specific board's LED connection, polarity, and assembly have not been confirmed. Treat the onboard LED as unavailable until tested or verified against the exact board revision/schematic. Do not hard-code GPIO8 or assume active-low behavior based only on generic board descriptions.

LED control should be encapsulated in a dedicated component. Board-specific GPIO and polarity belong in that component's configuration, not in the application command handler or sensor logic.

## Initial sensor connections

| ESP32-C3 board | VL53L0X breakout |
|---|---|
| 3.3V | VIN / VCC (verify module labeling and supported input) |
| GND | GND |
| Selected SDA GPIO | SDA |
| Selected SCL GPIO | SCL |

Exact ESP32-C3 GPIO assignments are not yet selected. Confirm the specific development board pinout before wiring. Do not assume pin numbers based on a different ESP32-C3 SuperMini variant.

## Power

Initial plan is to power the sensor from the development board's 3.3V rail. A single VL53L0X is expected to be a modest load, but the development board regulator also supplies the ESP32 and its activity-dependent current.

Begin with one sensor and USB power. Watch for resets, unstable behavior, or readings changing with radio activity. Do not infer regulator capability solely from the ESP32 chip specification; the development board regulator and thermal design matter.

Use 3.3V logic for the prototype. Inspect the sensor breakout to understand whether VIN feeds an onboard regulator and whether SDA/SCL are level-shifted. The generic GY-VL53L0XV2 listing does not establish its exact circuit design.

## I²C

The VL53L0X communicates over I²C. Determine whether the breakout contains SDA/SCL pull-up resistors before adding external pull-ups. Multiple parallel pull-ups can result in an unnecessarily low effective resistance.

For the first test, use short breadboard wires and a conservative I²C clock rate supported by the library and sensor. Record the configured bus rate in the test log.

## Decoupling

Start with the development board and sensor breakout's onboard capacitors. No extra capacitor is currently required for initial bring-up. If measurements indicate supply dips or noise, try a local 10 µF capacitor across sensor supply and ground, observing polarity for polarized parts. Additional bulk capacitance should be justified by measured behavior.

## Mechanical impact and collision considerations

The gate/arch or other structure placed on or beside the track is expected to be exposed to accidental RC vehicle impacts. This is a future design concern, not part of the current breadboard bring-up.

When the physical gate concept is developed, evaluate:
- Structural resilience, flexibility, breakaway behavior, stability, and how the structure behaves when struck.
- Protection and mounting of the sensor, wiring, battery, and electronics.
- Whether an impact, displacement, or toppled gate needs to be detected and reported to the controller.
- How to distinguish an impact/structure-fault indication from a normal vehicle-crossing timing event.
- How the gate should recover or be re-armed after an impact.

No impact sensor, mechanism, or event protocol has been selected. Do not add hardware for this until the mechanical concept and operational requirements are clearer.

## Assembly checks

- Verify module pin labels and orientation.
- Verify board 3.3V and GND pins with board documentation or a meter.
- Confirm headers are soldered; loose headers may need soldering.
- Inspect for shorts and reversed connections before powering.
- Keep first wiring short.
- Do not connect a 5V logic signal to ESP32 GPIO.

## Record during sensor bring-up

- Exact board markings/revision and pinout reference.
- Exact breakout markings and visible components.
- Header status and soldering performed.
- Measured 3.3V rail voltage with sensor attached and while ranging.
- I²C address and bus configuration.
- Sensor library/version and firmware commit.
- Resets, timeouts, anomalous readings, or wiring changes.
