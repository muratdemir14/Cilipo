# GitHub Actions

## Windows Build

`windows-build.yml` compiles the native Win32 application with the x86 MSVC toolchain, compiles the icon resource, and uploads `Cilipo.exe` as a workflow artifact.

- Runs on pushes to `main`, pull requests targeting `main`, and manual dispatch.
- Push a version tag such as `v0.1.0` to create a GitHub Release with the executable attached.
- The build sets the Win32 subsystem version to 5.00 and uses the Windows 2000 API version macros as compatibility intentions.

**Compatibility warning:** a successful build does not prove that the executable runs on Windows 2000, XP, or every later Windows version. The MSVC toolchain and its statically linked runtime may still have newer-OS dependencies. Test the produced executable on each claimed Windows version before publishing it as compatible.
