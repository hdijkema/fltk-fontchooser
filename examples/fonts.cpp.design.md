# Independent native-font host

The example registers native FLTK fonts, collects regular names and deduplicates
them before populating the widget. The parent window owns its chooser/note. A normal
commit copies the chosen name into the note; no engine/document/storage is involved.
The default row provider therefore demonstrates actual native font-name rendering.
--smoke schedules window closure for desktop CTest; normal startup is interactive.
Font registration is OS metadata access, not font installation or network IO.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
