# Reusable picker contract

Fl_Font_Chooser is an ordinary parent-owned Fl_Group containing editable input and
arrow. The header defines catalog/index access, candidate matching, explicit commit,
translated captions, optional preview drawing and widget-local/shared recent history.
It requires C++17 and FLTK only. No font files, document, storage or engine types
cross this API.

Catalog names are owned literal UTF-8. Selection indexes always address original
input order; sorted/filter rows do not renumber the catalog. -1 represents mixed/
empty. Setters/cancel/filter are silent; a deliberate click/Enter calls back once.
Unknown typed text is never an authored family. Shared history owns at most six
host-supplied names and is used only on the GUI thread; each widget keeps independent
selection. input() borrows the parent-owned native field.

Preview receives a clipped visible row and contrasted color, returns whether it
drew, and performs no document/widget mutations or modal IO. Borrowed host resources
must outlive all active callbacks. Errors fall back to native names. popup is a
nested native-menu loop; Escape/outside, hide/deactivation or owner teardown close
it. Public API.md describes exception, focus/grab and lifetime behavior.

## Compound appearance, 0.1.2

draw overrides the inherited group painter to supply one native field frame and
shared child fill. Public font/value/popup APIs and native parent ownership remain.
The private arrow follows native dropdown press timing; controls retain their input
editing, Space activation and font-preview-specific popup behavior.

## Font tab and effect delivery (2026-12-01)

SDK 0.2 adds expanded(bool)/expanded(): an editable native input and persistent full
native browser instead of the compact arrow. The mode switch is silent and forbidden
while a popup is active. Original catalog indexes, literal names, MRU and one callback
per user commit remain authoritative. The host supplies enough height for a 24-pixel
input plus list.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
