# Building Cilipo

Cilipo's first milestone is a small Win32 desktop application. The code avoids .NET and uses the Windows API directly.

## Important compatibility note

Windows 2000 is the minimum target. Current Visual Studio toolchains and SDKs may no longer support that operating system as a runtime target. Use a compiler/toolchain capable of producing binaries for the Windows 2000 API baseline, and verify the resulting executable on an actual Windows 2000 environment.

Do not assume that a successful build on Windows 10 or 11 proves compatibility with Windows 2000.

## Initial source

- Entry point: `src/main.cpp`
- API: Win32
- Language baseline: conservative C++ / Win32
- External runtime: none intended

## Planned build system

A reproducible build configuration will be added after the legacy compiler and Windows SDK baseline is selected. The project will not silently raise its minimum Windows version to make a modern CI runner pass.

## Planned verification matrix

- Windows 2000
- Windows XP
- Windows Vista
- Windows 7
- Windows 8 and 8.1
- Windows 10
- Windows 11

Each version must be tested separately, including window resizing, native theme behavior, clipboard capture, and full-screen transitions.
