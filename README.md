# Cilipo

**Lightweight Clipboard Manager for Windows 2000–11**

Cilipo is a lightweight native Windows clipboard-history application. It aims to adapt to the host Windows appearance by using native controls and the system theme.

## Features in the current source milestone

- Native Win32 window and controls
- Text clipboard capture using the legacy clipboard viewer chain
- Persistent local text history (survives app exits and Windows restarts)
- Duplicate text suppression
- Copy selected history item back to the clipboard
- Clear current history
- Full-screen toggle with F11 or Alt+Enter; Esc exits full screen
- Application icon resource sourced from `assets/cilipo.ico`

## Compatibility target

Windows 2000 and newer: Windows XP, Vista, 7, 8/8.1, 10 and 11. This is a **target**, not a claim that every version has already been tested. Verify builds on real or virtual installations of each Windows version before release.

## Current limitations

Only plain text is captured. History is stored locally in the current Windows user profile under `%APPDATA%\\Cilipo\\history.dat`; it is restored on launch and is not uploaded. Search, pinning, tray support, export, and installer packages are planned for later milestones.

## Build

See [docs/BUILDING.md](docs/BUILDING.md). The project intentionally avoids a .NET runtime dependency. Select and document a compiler capable of producing binaries for the Windows 2000 API baseline before adding automated build jobs.

## License

MIT. See [LICENSE](LICENSE).
