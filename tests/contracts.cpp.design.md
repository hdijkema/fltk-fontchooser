# Synthetic native behavioral qualification

The desktop fixture owns two parent-owned choosers with a shared explicit MRU,
synthetic available names and an injected row painter. It verifies silent setters,
invalid-catalog rollback, Unicode substring matching, exact typed commits, unknown
input rejection and recent-name deduplication. Shared history must not change the
other widget's independent selection.

Ready-state timer probes operate actual popup search fields and keyboard handlers,
waiting for the observable native grab rather than assuming show has returned.
Escape and outside click preserve committed selection/callback count; search/Enter
chooses the original catalog index exactly once. Visible-row painter counts are
bounded below the large supplied catalog. Light/dark captures are optional under
an explicit output directory; no default state is read/written. Deleting the host
chooser during its nested popup must release native grabs without another callback.

The same source is compiled against the separately installed SDK, so public headers/
exports/runtime ownership receive real consumer coverage. Tests use synthetic
lists/UI only, never Word, recovery, patient files or OS clipboard. A native display
is required; physical IME/accessibility and other platforms are not claimed.

## Pointer and style feedback

Light/dark probes move through the actual popup search/list/header by scoped FLTK
event coordinates. They verify a different row gains a visible background, restores
exactly after leaving and never changes the native candidate or commit count.
Windows WM_SETCURSOR/GetCursor checks the popup's own HWND for the actual arrow
versus insertion cursor; this does not physically move the desktop pointer. An
inner-button pixel check catches a blank choice glyph without counting its border.
Optional explicit captures retain the hovered row. Installed consumers execute the
same contract source; non-Windows cursor internals are not qualified.

The 0.1.2 fixture compares the composed field geometry with an actual native
Fl_Input_Choice and opens the font popup through its real arrow's left-press path.
Cancellation followed by release preserves callback count, selection and MRU.

A field-only repaint must retain visible arrow glyph pixels. Drag/release after
popup cancellation must leave the arrow unpressed and emit no additional callback.

## Native modal stacking regression

A synthetic large modal parent opens the actual popup. The fixture checks
active modal identity, Windows GW_OWNER and native stacking order after explicitly
raising the parent with SetWindowPos. The popup must remain above its owner; close
must restore that owner and release the grab. This tests the reported occlusion
bug, which a capture of the popup alone cannot establish. No desktop screenshot,
physical pointer movement or user document is involved.

## Font tab and effect delivery (2026-12-01)

A separate synthetic expanded control verifies visible list/hidden arrow, Down focus,
original-index commit exactly once and silent return to compact mode. Existing native
modal ownership, glyph/cursor/hover, cancellation and teardown fixtures still run
against source and installed packages.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
