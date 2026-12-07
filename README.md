# fltk-fontchooser

A reusable C++17/FLTK 1.4.5 font-family chooser: editable input, Unicode substring
filtering, alphabetic preview rows, recent families and keyboard navigation. The
dropdown fits the screen and shrinks for small result sets. Font names are literal
UTF-8; programmatic catalog indexes remain stable regardless of display order.

```cmake
find_package(fltk-fontchooser 0.1 CONFIG REQUIRED)
target_link_libraries(myapp PRIVATE fltk-fontchooser::fltk-fontchooser)
```

```cpp
#include <fltk_fontchooser/font_chooser.h>
auto* fonts = new Fl_Font_Chooser(20, 20, 240, 30);
fonts->fonts({"Arial", "Century", "Liberation Serif"});
fonts->value(1); // Silent setter; parent owns the widget.
fonts->callback([](Fl_Widget* widget, void*) {
    auto& chooser = *static_cast<Fl_Font_Chooser*>(widget);
    // Apply chooser.family() through the host's document command.
});
```

The host supplies available names. Default previews use registered native FLTK
faces, with plain UI text if no matching face exists. An optional row callback can
draw exact engine-backed previews; the library depends only on FLTK, not Turjan,
Typelior, SQLite, font engines or a service. Recent history is widget-local unless
the host attaches shared session history; the widget performs no disk IO.

Arrow/F4/Down opens the popup. Type in the search field, navigate with Up/Down/
PageUp/PageDown and press Enter, or click a row. Escape and outside clicks cancel.
Typing an exact available family in the closed field and pressing Enter also
commits. Unknown text is not applied. Selecting calls the ordinary FLTK callback
once; setters/filtering/cancellation are silent. No hover command authors content.

Build with an explicit FLTK_DIR; configuration never downloads dependencies:

```powershell
cmake -S . -B build/native -DFLTK_DIR=<installed-FLTK-CMake-dir> -DFLTK_FONTCHOOSER_TESTS=ON
cmake --build build/native --config Release
ctest --test-dir build/native -C Release --output-on-failure
cmake --install build/native --config Release --prefix build/install
```

fontchooser-example is an independent interactive native-font host. Tests require
a Windows desktop and use synthetic state; other operating systems/physical IME/
screen-reader access have not been qualified. There is no cloud-font download,
theme/document-font grouping, font installation or font-variant selection UI yet.

[API](API.md), [modules](docs/MODULES.md), [development](docs/DEVELOPMENT.md) and
[reuse decision](docs/adr/001-native-font-chooser.md) document behavior and ownership.
Sources retain the repository's LGPL-2.0-only WITH FLTK-exception licensing.

Version 0.1.1 uses native-scheme choice-arrow drawing, an arrow cursor over preview
rows and a palette-derived per-row hover accent. Search retains its insertion
cursor. Hover does not select a font; the widget remains FLTK-only.

The 0.1.2 closed field follows native Fl_Input_Choice geometry: one outer frame,
flat inset input/arrow and a standard scheme-dependent glyph. Font popup search,
visible previews and MRU behavior remain specific to font selection.

Version 0.1.3 corrects native popup stacking inside modal dialogs.
Synthetic Windows tests check native ownership/ordering and parent restoration,
including when the parent is raised while its popup is open.

Expanded mode (0.2) reuses the native input/browser and the existing catalog,
index/callback/MRU authority. It is intended for always-visible dialog family lists;
compact ribbon controls retain their existing popup presentation. Source and
installed fixtures exercise both modes. See the [API](API.md).

## Project license

Original project code is licensed under **LGPL-2.0-only WITH FLTK-exception**, matching
FLTK's LGPL version 2 plus its exception. See [LICENSE](LICENSE) for the full
grant and [licensing scope](docs/LICENSING.md) for third-party boundaries.

fltk-fontchooser is based in part on the work of the
[FLTK project](https://www.fltk.org/).

## Mouse selection in 0.2.1

Clicking the already-preselected popup row now commits, including filtered single-result lists and a row reached by keyboard navigation. Native press/release regressions cover this alongside ordinary different-row clicks; the original behavior failed the preselected-row case.
