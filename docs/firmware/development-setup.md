# Firmware Development Setup

**Last updated:** December 3, 2026

## Toolchain

The project is currently developed with:

- ESP-IDF 6.1.1, installed through Espressif's ESP-IDF Installation Manager.
- VS Code with the Espressif ESP-IDF extension.
- Wokwi extension for ESP32-C3 simulation.
- ESP32-C3 target (`esp32c3`).
- Physical ESP32-C3 SuperMini development board.

The firmware project is located at `firmware/gate-node`. Open that directory as the VS Code workspace root when using the ESP-IDF extension.

## Build and flash

From the `firmware/gate-node` project directory:

```powershell
idf.py build
idf.py flash
idf.py monitor
```

The physical board has been flashed successfully and its interactive Console REPL has been verified.

For a fresh configuration after changing project CMake files or component layout:

```powershell
idf.py reconfigure
```

This reruns CMake configuration and regenerates build-system files; it does not compile the firmware by itself. `idf.py build` performs configuration when needed and then compiles/links the project.

When moving or renaming the project directory, generated build files may retain old absolute paths. After a project path change, use:

```powershell
idf.py fullclean
idf.py build
```

The `fullclean` command removes generated build artifacts while preserving the project configuration file.

## Native USB Serial/JTAG console

The physical ESP32-C3 board is using its native USB Serial/JTAG interface for the interactive standard-I/O console.

Configure this through Menuconfig:

1. Run `idf.py menuconfig`.
2. Navigate to **Component config → ESP-STDIO → Channel for console output**.
3. Select **USB Serial/JTAG Controller**.
4. Save and exit.

The expected setting is:

```ini
CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG=y
```

This is the primary standard-I/O console selection, allowing the ESP-IDF REPL to receive commands as well as print output. Selecting a flashing interface and selecting the application's console interface are separate configuration decisions.

## Project and component layout

ESP-IDF discovers project-local components from the project-level `components/` directory. Components belong alongside `main`, not nested inside it.

Expected shape:

```text
firmware/gate-node/
├── CMakeLists.txt
├── main/
│   ├── CMakeLists.txt
│   └── app_main.c
├── components/
│   └── <component-name>/
│       ├── CMakeLists.txt
│       ├── <component-source>.c
│       └── include/
│           └── <component-header>.h
├── sdkconfig
└── sdkconfig.defaults
```

The main component declares dependencies on local components using `REQUIRES` or `PRIV_REQUIRES`. A component's own public include directory is declared with `INCLUDE_DIRS` in that component's `idf_component_register()`.

## Wokwi scope

The initial Wokwi circuit models an ESP32-C3 DevKitM-1 with an external LED and series resistor on GPIO4. This validated the ESP-IDF build and LEDC/REPL exercise in simulation.

It does **not** confirm the pin or polarity of the physical SuperMini's onboard LED. Do not reuse the simulated GPIO4 assignment as a physical-board fact.

## Local configuration

- `sdkconfig` contains the active local Kconfig selection and is generated/maintained by Menuconfig.
- `sdkconfig.defaults` contains project defaults intended for a fresh configuration.
- Generated build output belongs in `build/` and should not be committed.
- Do not edit generated `sdkconfig.h` by hand.
