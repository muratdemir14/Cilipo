# Cilipo

**Lightweight Clipboard Manager for Windows 2000–11**

Cilipo is a lightweight, native Windows clipboard-history application. Its goal is to feel at home on every supported Windows version by using the operating system's native controls and visual theme.

## Goals

- Target Windows 2000 and newer, including Windows XP, Vista, 7, 8/8.1, 10 and 11.
- Adapt to the host Windows appearance instead of forcing one modern design everywhere.
- Offer normal, maximized and full-screen window modes.
- Keep the core application small, fast and usable offline.
- Provide clipboard history, search, pinned entries and text export as the project develops.
- Support both portable and installer distributions.

## Current status

**Early development — not a finished application.**

The first source milestone is a minimal Win32 application shell. Clipboard history and compatibility are being implemented incrementally. Windows 2000 support must be verified on real Windows 2000 / compatible virtual machines before a release is declared.

## Build

The source uses the Win32 API and is intentionally written without a .NET dependency. See [BUILDING.md](docs/BUILDING.md) for the initial build notes.

## Compatibility policy

Cilipo aims to use APIs available on Windows 2000 wherever possible. Newer visual effects and optional APIs must be detected at runtime and skipped when unavailable. A successful build on a modern Windows machine does not by itself prove Windows 2000 compatibility.

## License

MIT. See [LICENSE](LICENSE).
