# ADR-006: Command Binding Framework

- **Status:** Accepted direction; implementation deferred
- **Date:** 2026-12-03

## Context

The initial development interface uses ESP-IDF's `esp_console` REPL. The first LED command was implemented as a single handler containing command selection, argument parsing, validation, and function invocation.

As commands are added for sensors, gate detection, and system diagnostics, repeating this hand-written dispatch logic will become noisy. A thin wrapper around `esp_console` alone does not provide enough value to justify a separate component.

## Decision

Adopt **Command Binding Framework** as the name and direction for a future development-command facility, but defer implementation until the minimum Phase 1 sensor path is working.

The intended design is an explicit C binding model:

- A binding associates command metadata with a target function.
- A binding macro generates a console-compatible adapter for a supported function signature.
- The adapter parses and validates CLI arguments, then calls the original function.
- Each command maps to a specific function rather than a large hand-written subcommand dispatcher.
- Optional captured context may approximate partial application/closures for functions that need an instance or fixed argument.
- Command groups/subcommand routing is generic rather than implemented separately for each functional component.
- Registration remains explicit initially. Automatic discovery is not part of the first version.
- Functional APIs remain ordinary C APIs. They are not modified, instrumented, or made dependent on the console merely to expose a command.
- ESP-IDF `esp_console` is the initial transport. The binding/invocation model should not depend on ESP-IDF command-handler signatures.

The current ESP-IDF REPL may continue to be used directly for bring-up. No separate thin `dev_console` wrapper is required in the meantime.

## Rationale

The framework should eliminate repetitive command adapters and dispatch blocks while preserving functional component boundaries. It should make command exposure declarative and explicit without requiring automatic registration, reflection, or a universal macro capable of handling arbitrary C signatures.

This is a C implementation combining command descriptors, function pointers, generated adapters, argument parsing, and explicit registration. The pattern is referred to in project documentation as a **Command Binding Framework**.

## Consequences

- Initial implementation should support a small, explicit set of function signatures (for example, zero arguments and one `uint8_t` argument).
- Parsing and validation logic should live in reusable functions, not be duplicated inside macros.
- Generated adapters should be ordinary C functions so they remain debuggable.
- Binding declarations should have static lifetime when their descriptors are registered with ESP-IDF.
- The framework should report command invocation results, but this does not automatically instrument or observe calls made directly by other application code.
- General observability, logging interception, automatic discovery, and non-serial transports are outside the initial scope.

## Revisit when

- The sensor acquisition path is established and development commands are growing.
- Hand-written command handlers are creating meaningful duplication.
- A concrete set of subsystem APIs is ready to be exposed through bindings.

At that point, define the descriptor model and supported macro signatures before adding more elaborate preprocessor or linker-section techniques.
