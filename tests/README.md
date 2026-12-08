# Tests

Manual test checklist for the first clipboard milestone:

1. Build with a toolchain targeting the Windows 2000 API baseline.
2. Run on each supported Windows version in an isolated test environment.
3. Copy plain text in another application and verify it appears in Cilipo.
4. Select a history item and use **Copy**; paste it into another application.
5. Copy the same text twice and verify the duplicate is not added.
6. Use **Clear history** and verify the list is empty.
7. Test F11, Alt+Enter, and Esc window behavior.
8. Run alongside another clipboard manager and verify clipboard notifications continue to propagate.

Do not mark an operating system as supported until it has been tested on that OS.
