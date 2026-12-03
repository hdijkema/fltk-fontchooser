# ADR-001: Native reusable font-family chooser

Date: 2026-12-01. Status: implemented initial native family-selection profile.

## Make or Reuse Open Source

Reuse FLTK input/button/menu-window/browser/scrollbar, Unicode case mapping, font
registration and drawing. Extend native browser row drawing in a compact independent
component rather than replacing FLTK's input/scrolling/font APIs. An ordinary
Fl_Choice lacks a searchable editable field, bounded per-face row previews and MRU
sections; a document/GUI framework would add unnecessary dependencies. No fork,
commercial component, service or normal-build network access is required.

The widget owns UTF-8 names and candidate/committed selection, not font files or
document commands. Original catalog indexes remain stable; filtered display order
is alphabetic. A host preview callback permits canonical rendering without a
dependency on Turjan; standalone consumers retain native font-name previews. Visible
rows only are drawn. Shared session history is explicit and performs no IO.

Native popup lifetime restores focus/grab and supports cancellation, nested modal
hosts and owner teardown. Captions/colors are host-controlled. Tests use actual
native search/keyboard/commit/cancel paths and an installed consumer. Typelior owns
the exact engine-backed rendering/cache and document atomicity proof.

C++17/FLTK-only public dependencies keep source/build/maintenance independent and
small. Existing LGPL-2.0 + FLTK exception licensing remains. Windows is the qualified platform;
screen-reader/IME/other-platform and representative performance work remains.
Cloud fonts, theme-font catalogs and style/weight selection are outside this first
slice. Exact engine fallbacks and PDF behavior remain the host's responsibility.

Primary APIs: [FLTK Browser](https://www.fltk.org/doc-1.4/classFl__Browser.html),
[Menu Window](https://www.fltk.org/doc-1.4/classFl__Menu__Window.html), and the installed
1.4.5 public headers. Tests and source-backed contracts take precedence over a
visual resemblance to Word; no Word/accessibility equivalence is claimed.

## Pointer/style correction, version 0.1.1

Source inspection of FLTK 1.4.5 fl_draw.H and Fl_Input_Choice.H supports reusing
fl_draw_arrow(FL_ARROW_CHOICE) rather than a label-symbol workaround. Retain the
host/native box, palette and editing face, with list hover derived from those
colors. Reuse native browser row damage and cursor APIs; do not introduce a skin,
font dependency or new selection model. Windows tests verify glyph visibility,
arrow/insertion cursors, light/dark row hover and unchanged selection/callbacks.
Source native/example 2/2 and installed consumer 1/1 pass. This extends the initial
Make or Reuse Open Source decision with no new dependency/public API.

## Modal menu correction (2026-12-01)

Make or Reuse Open Source: reuse the existing FLTK modal-menu mechanism.
Source inspection of FLTK 1.4.5 Fl_Menu.cxx shows its window_with_items
constructor calling set_modal; Fl_Menu_Window.cxx constructors alone do not.
The WinAPI driver creates transient ownership for modal/non-modal windows.
Use that same mechanism instead of a Windows-only always-on-top workaround.
Native ownership/raise-order tests cover the original reported failure.
No new dependency, license change or document representation is needed.

## Expanded dialog presentation, version 0.2

Make or Reuse Open Source: extend the existing component with a persistent native
input/browser presentation instead of building another family catalog or a host
widget. Keep the same original-index selection, literal Unicode names, MRU and
commit callback. Reuse Fl_Hold_Browser for selection/scroll/focus and leave compact
popup preview behavior intact. Source/installed fixtures qualify mode switching,
list commit and keyboard focus. No dependency or license change is introduced.
