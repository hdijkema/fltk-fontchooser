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

The popup implementation also owns temporary modal-menu lifetime. The native
contract fixture checks Windows ownership and stacking above an active dialog;
the host does not need to implement window-order workarounds.

Expanded mode (0.2) reuses the native input/browser and the existing catalog,
index/callback/MRU authority. It is intended for always-visible dialog family lists;
compact ribbon controls retain their existing popup presentation. Source and
installed fixtures exercise both modes. See the [API](../API.md).

## Mouse qualification

[tests/mouse.cpp](../tests/mouse.cpp) dispatches real native press/release events through the popup and checks unchanged preselection. See its adjacent design for controlled failure and scope.
