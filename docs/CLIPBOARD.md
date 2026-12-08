# Clipboard history implementation

The initial capture implementation uses the legacy clipboard viewer chain (`SetClipboardViewer`, `WM_DRAWCLIPBOARD`, and `ChangeClipboardChain`) so it does not depend on the Vista-era `AddClipboardFormatListener` API.

Current behavior:

- Captures non-empty text clipboard updates while Cilipo is running.
- Stores entries in the in-memory list for the current session.
- Avoids adding an identical entry already present in the list.
- Copies the selected history entry back to the system clipboard.
- Clears the visible in-memory history.

Limitations for this milestone:

- History is not persisted after closing the application.
- Only text clipboard formats are captured; images and files are not yet supported.
- Clipboard viewer chains are a legacy system mechanism and require careful testing with multiple clipboard viewers.
- No automatic startup, tray integration, privacy controls, or history size setting yet.
