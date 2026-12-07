# Independent build and qualification

Use the existing CMake target with installed FLTK 1.4.5. C++17 is the only language
requirement; no FetchContent or network fallback exists. The optional example uses
native FLTK font registration. Enable FLTK_FONTCHOOSER_TESTS for display-dependent
contracts and the example smoke test. Install the static SDK, then configure
tests/consumer separately against that prefix and the FLTK SDK.

Tests use synthetic family lists/state and optional explicit capture directories,
never recovery/patient files or the OS clipboard. Popup probes wait for observable
native readiness rather than assuming a timer fires after window creation. Run
GUI suites sequentially; do not build/link an executable while a capture uses it.
Physical keyboard/IME input, accessibility and non-Windows platforms need separate
qualification. Optional PNG capture uses fltk::images only in developer tests.

Every maintained source/header/CMake/template has an adjacent design. Update these
with the behavior and public API; keep any future document-engine integration in
the consumer. The repository license remains LGPL-2.0-only WITH FLTK-exception, with FLTK supplied
independently under its existing distribution terms.

## Qualified Windows profile

MSVC Release: native contracts/example **2/2**, independent installed consumer
**1/1**. The previously intermittent timer-driven close case passes **five**
consecutive focused runs after hiding completion and bounding the nested wait.
Actual light/dark native captures are inspected. No new C++ compiler warnings.
This is bounded functional evidence, not a representative performance/accessibility
or other-platform claim.

## Pointer/theme feedback, 0.1.1

The owner/input supplies the popup palette and editing properties. Native choice
arrow drawing replaces a font/symbol label. Hover is separate row paint state,
updated after native events so scrolling is included; only old/new rows redraw.
Windows/MSVC Release native contracts/example pass 2/2; installed consumer passes
1/1. Tests check visible glyph/hover pixels and the actual native cursor without
moving the desktop pointer. Typelior source/installed suites pass 17/17 each and
actual light/dark captures retain canonical per-face names.

## Native field composition, 0.1.2

Font chooser/size input must share one outer frame, native insets and arrow width.
The contracts compare actual FLTK geometry and exercise dropdown press/cancel/
release. Do not add a separately framed command button inside the composed field.

## Modal popup ownership

The popup explicitly calls set_modal before show, matching FLTK 1.4.5's
own menu-window construction. Fl_Menu_Window alone does not set that flag. On
Windows it supplies transient ownership through FLTK's native driver, keeps the
popup above the active dialog and permits its editable/list controls to receive
focus. Hide restores the preceding modal through FLTK; scoped focus/grab cleanup
still runs on cancel, exceptions and anchor teardown. No global topmost flag,
platform-specific production code or new public API is introduced.

A synthetic large modal parent opens the actual popup. The fixture checks
active modal identity, Windows GW_OWNER and native stacking order after explicitly
raising the parent with SetWindowPos. The popup must remain above its owner; close
must restore that owner and release the grab. This tests the reported occlusion
bug, which a capture of the popup alone cannot establish. No desktop screenshot,
physical pointer movement or user document is involved.

Expanded mode (0.2) reuses the native input/browser and the existing catalog,
index/callback/MRU authority. It is intended for always-visible dialog family lists;
compact ribbon controls retain their existing popup presentation. Source and
installed fixtures exercise both modes. See the [API](../API.md).

## Mouse release regression

Run fontchooser-mouse with the other serial desktop cases. The preselected-row case fails under FL_WHEN_RELEASE and passes under FL_WHEN_RELEASE_ALWAYS. Do not replace native event dispatch with do_callback: that bypasses the bug.
