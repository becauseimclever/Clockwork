# Firmware

This directory is reserved for C/C++ firmware built with the Raspberry Pi Pico
SDK. No build target exists yet.

The [working specification](../docs/project-spec.md) proposes a Pimoroni PGA2350
(RP2350) and a TMC2209 driver. Confirm the SDK board definition and actual wiring
before adding board-specific configuration.

## First milestone: continuous motion

- Define the STEP, DIR, and enable pins from the confirmed wiring.
- Make motor steps per revolution, driver microstepping, and the target step rate
  explicit configuration.
- Generate continuous, deterministic step pulses that meet the driver's timing
  requirements, without coupling pulse timing to logging or future networking.
- Define safe startup/disable behavior and validate the driver configuration and
  motor current limit before powered testing.
- Verify pulse timing and sustained motor motion on the bench before connecting
  the clock mechanism.

Homing sensors, wireless connectivity, and clock synchronization are later
milestones, not prerequisites for initial motor bring-up.

## Source and build layout

When implementation begins, place the top-level `CMakeLists.txt` here, C/C++
source under `src`, and headers under `include` as needed. Keep the Pico SDK
external to versioned source; a local `.pico-sdk` checkout is ignored.

Use an out-of-source build directory named `build` or `build-<configuration>`
inside this directory. Document the required SDK/toolchain versions, board
selection, build commands, and flashing procedure here when the first target is
added.
