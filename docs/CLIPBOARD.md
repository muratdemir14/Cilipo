# Clipboard history

Cilipo uses the legacy clipboard viewer chain to observe clipboard updates on its Windows 2000 compatibility path.

## Persistent history

Captured plain-text entries are stored locally in `%APPDATA%\\Cilipo\\history.dat`.

The file is scoped to the current Windows user profile. Cilipo restores records at startup and appends each new, non-duplicate text entry to disk. Clear history clears both the visible list and saved file. Records use a length-prefixed binary format based on the build's TCHAR character width. An incomplete final record is ignored during load. History is not synchronized or uploaded.

Only plain text is currently captured. Images, files, rich text, search, pinning, and retention limits are not implemented yet.

## Compatibility and testing

The storage uses basic Win32 file and environment APIs intended for the Windows 2000 baseline. This compatibility has not yet been verified by compiling and running on Windows 2000.

Manual checks:
- Copy text, close Cilipo, reopen it, and verify it remains.
- Restart Windows and verify it remains after launching Cilipo.
- Clear history, close and reopen Cilipo, and verify saved history is empty.
- Test multiple entries and a large entry near the 32,767-character limit.
