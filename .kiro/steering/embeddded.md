---
inclusion: auto
---

# Embedded C++ Development

## Toolchain
- Use PlatformIO CLI for build, test and upload.
- Use C++ with the Arduino framework.
- Manage dependencies through platformio.ini.

## Architecture
- Separate hardware drivers from application logic.
- Use header and source files for independent modules.
- Prefer composition over inheritance.
- Keep main.cpp focused on initialization and orchestration.

## Embedded constraints
- Prefer non-blocking operations using millis() over delay().
- Avoid unnecessary dynamic memory allocation.
- Consider RAM, flash usage and timing constraints.
- Use fixed-width integer types where appropriate.
- Preserve existing pin assignments and hardware behavior.

## Verification
- Run pio run after implementation changes.
- Run relevant tests using pio test.
- Review compiler warnings and memory usage.
- Never upload firmware to physical hardware without explicit user approval.
- Clearly distinguish verified behavior from assumptions requiring hardware testing.