# UTFuel project instructions

These instructions apply to all work in this repository, including work by people and coding agents.

## Project scope

- UTFuel is firmware for an automotive ECU. The current build is a portable C11 HOST implementation used to exercise firmware logic and its text protocol.
- The project README describes an academic proof of concept. Do not present this firmware as ready for installation or use in a vehicle.
- The planned ECU separates the main STM32 control firmware from an ESP32 touch-GUI firmware. Keep that ESP32 role distinct from the external ESP32-S3 signal simulator described in hardware-interface documentation; the internal link and protocol are not decided yet.
- Treat STM32, vehicle, and physical simulator features as planned unless source code and a build target show they are implemented. Markdown placeholders under subsystem directories describe plans, not working features.
- Keep hardware access behind `firmware/hal`. Do not put platform-specific I/O in engine logic or the core.
- The `UTFuel-TestBench` directory is a related project. Change it only when the task explicitly includes the TestBench.

## Before changing code

- Read the relevant implementation, its headers, related tests, and documentation. Check for existing behavior before changing interfaces.
- Keep changes focused on the requested behavior. Do not silently change protocol units, field order, calibration, or vehicle assumptions.
- When code and documentation disagree, identify the mismatch and update the relevant documentation with any intentional behavior change.
- Do not treat temporary vehicle configuration values as validated values for a real vehicle.

## C and firmware conventions

- Use standard C11. Keep code portable across the HOST build and intended embedded targets; avoid compiler-specific features unless the target requires them and the use is documented.
- Follow the existing style: `utfuel_` names for public project symbols, descriptive names, braces on their own lines, and explicit validation of pointer and buffer arguments.
- Keep module interfaces in the matching header. Prefer small functions with clear input/output behavior.
- Check numeric conversions, buffer sizes, and failure paths. Do not allow malformed external input to partially update published state.
- Keep engine calculations independent of transport and hardware details. Put calibration and vehicle-specific values in configuration, not scattered through calculations.
- Avoid adding dependencies unless the task requires them and the build impact is documented.

## Protocol and compatibility

- The UTFuel text protocol is documented in `docs/protocols/utfuel-protocol-v0.1.md`; the implementation is in `firmware/communication`.
- Keep field order, units, delimiters, and newline behavior consistent between implementation, documentation, and tests.
- If a protocol change is necessary, update its version or explicitly document compatibility impact, then update all affected callers and tests in the same change.
- Reject malformed, out-of-range, or non-finite input safely. Do not invent engineering limits where the project has not defined them; document proposed limits before applying them.

## Tests and verification

- Add or update focused tests when behavior changes. Keep tests deterministic and independent of physical ECU hardware.
- The project uses CMake and CTest. A typical HOST verification is:

  ```sh
  cmake -S . -B build
  cmake --build build --config Debug
  ctest --test-dir build -C Debug --output-on-failure
  ```

- If a build or test cannot be run, state that clearly and give the reason. Do not claim verification that was not performed.

## Documentation and completion

- Update the relevant documentation when behavior, interfaces, protocol, configuration, or build steps change.
- Keep documentation clear about what works now, what is temporary, and what is planned or still TBD.
- In a change summary, state what changed and what verification was run. Call out any known limitation that affects use of the change.
