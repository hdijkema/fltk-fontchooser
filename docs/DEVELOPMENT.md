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
the consumer. The repository license remains LGPL-2.1-or-later, with FLTK supplied
independently under its existing distribution terms.

## Qualified Windows profile

MSVC Release: native contracts/example **2/2**, independent installed consumer
**1/1**. The previously intermittent timer-driven close case passes **five**
consecutive focused runs after hiding completion and bounding the nested wait.
Actual light/dark native captures are inspected. No new C++ compiler warnings.
This is bounded functional evidence, not a representative performance/accessibility
or other-platform claim.
