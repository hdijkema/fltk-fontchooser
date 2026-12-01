# Module map

- [Public contract](../include/fltk_fontchooser/font_chooser.h.design.md): stable
  catalog selection, callbacks, borrowed input, previews and shared session MRU.
- [Implementation](../src/font_chooser.cpp.design.md): native input/button, popup
  lists, filtering, previews, geometry, event routing and scoped lifetime cleanup.
- [Build/export](../CMakeLists.txt.design.md) and
  [package](../cmake/fltk-fontchooser-config.cmake.in.design.md): offline FLTK-only SDK.
- [Native contracts](../tests/contracts.cpp.design.md) and
  [installed consumer](../tests/consumer/CMakeLists.txt.design.md): actual search,
  commit/cancel, shared state, themes, bounded drawing and teardown.
- [Example](../examples/fonts.cpp.design.md): independent native-font host.

Host -> owned family strings / optional preview callback -> chooser candidate search
-> explicit user commit -> host FLTK callback -> host command validation. The
chooser has no knowledge of the host's document, format, renderer or undo history.
