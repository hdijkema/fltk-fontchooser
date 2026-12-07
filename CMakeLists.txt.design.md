# Standalone offline component and SDK

Build a static C++17 library with the fltk-fontchooser::fltk-fontchooser alias and
installed namespace target. Reuse an existing fltk::fltk or require installed
FLTK 1.4.5; never download a fallback. Only native developer captures require
fltk::images. The optional example is enabled for a top-level build, not consumers.
Tests are opt-in/display-dependent and use synthetic state.

Install the archive, public headers/design and generated config/version/targets.
The config checks FLTK transitively without document/runtime dependencies. Native
contracts and example smoke establish source behavior; tests/consumer configures
separately against the installed package. The repository's license remains intact.

Version 0.1.1 packages native-scheme choice drawing and pointer/hover feedback.
The public chooser header and FLTK-only dependency boundary are unchanged.

Current dropdown-composition update requires 0.1.2. Source and installed
consumers retain native FLTK controls and independently verify the updated package.

Patch SDK 0.1.3 includes corrected modal popup ownership without API/ABI
changes. Rebuild static consumers to receive the implementation correction.

## Font tab and effect delivery (2026-12-01)

Package discovery/export now requires rebuilt Turjan SDK 0.5 for appended
character/shaping structures. Native fontchooser source/installed consumers use SDK 0.2
for expanded list presentation. Core-only discovery still excludes GUI/layout/render
dependencies; normal builds remain offline.

## Mouse regression and package 0.2.1

Adds fontchooser-mouse-tests beside contracts/example; the serial desktop CTest has a 20-second timeout. The exported 0.2.1 package contains the corrected native browser acceptance policy without a public API change.
