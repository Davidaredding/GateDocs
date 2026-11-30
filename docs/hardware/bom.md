# Bill of Materials

**Status:** Phase 1 procurement placed; later-phase items are planning candidates only.  
**Last updated:** November 30, 2026

## Phase 1 — Ordered

| Item | Description / selected listing | Qty | Status | Notes |
|---|---|---:|---|---|
| ESP32 development board | Teyleten Robot ESP32-C3 Supermini development board | 3 | Ordered | Initial firmware platform; confirm exact board pinout and USB interface on arrival. |
| ToF sensor breakout | Qoroos GY-VL53L0XV2 VL53L0X 940 nm module | 5 | Ordered | Generic breakout; inspect regulator, level shifters, pull-ups, pin labels, and headers. |
| Breadboard / jumper kit | Yakomon solderless breadboard and jumper-wire kit, four boards | 1 kit | Ordered | Listing indicates multiple 830/400 tie-point boards and jumper wires. Verify contents. |
| USB cable | Silkland USB4 / Thunderbolt 4 USB-C cable, 4 ft | 1 | Ordered | Intended for data/programming and power; verify compatibility with board. |

## Existing tools / assumed available

| Item | Status | Notes |
|---|---|---|
| Soldering iron | Available | May be needed if header pins are supplied loose. |
| Solder | Assumed available | Check before assembly. |
| Development computer | Available | Firmware development and serial logging. |
| USB power source | Available / assumed | Known-good source for Phase 1. |

## Phase 1 — Not currently required

| Item | Decision | Rationale |
|---|---|---|
| Separate 3.3V/5V breadboard supply | Defer | Start with ESP32 development board's 3.3V rail. |
| Resistors | Defer | Breakout may already include I²C pull-ups; inspect before adding. |
| Capacitors | Defer | Start with onboard decoupling; add local capacitance only if needed. |
| Battery and battery holder | Defer to Phase 2 | USB-powered validation first. |
| Buck converter | Defer to Phase 2 | Select based on measured load and battery design. |
| Second/third complete gate hardware | Defer | Current boards/sensors provide spares; multi-gate work follows validation. |

## Later-phase candidates (not procurement commitments)

- 2S lithium-ion battery pack using 18650 cells; capacity TBD from measured current/runtime.
- Buck converter with suitable transient/peak-current margin.
- Power switch, battery retention, and suitable connectors.
- Local bulk and decoupling capacitors as indicated by power measurements.
- Battery voltage monitoring, if useful.
- Additional gate hardware and controller communications hardware, selected after architecture experiments.

## BOM maintenance conventions

Use one row per distinct item. Record quantity, exact manufacturer/part number or listing where known, vendor, order/delivery status, and design phase. Clearly distinguish ordered, received, tested, selected, candidate, and deferred items. Do not treat a marketplace listing title as a verified electrical specification.
