// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_fontchooser/font_chooser.h>
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Box.H>
#include <algorithm>
#include <string>
#include <vector>

// Standalone native-font host: no document engine, disk state or application SDK.
int main(int argc,char** argv) {
    Fl::scheme("gtk+");
    std::vector<std::string> families;
    const auto count = Fl::set_fonts();
    for (Fl_Font i = 0; i < count; ++i) { int flags = 0; const auto* name = Fl::get_font_name(i,&flags); if (name && !flags) families.emplace_back(name); }
    std::sort(families.begin(),families.end()); families.erase(std::unique(families.begin(),families.end()),families.end());
    Fl_Double_Window window(520,200,"Reusable font chooser");
    auto* chooser = new Fl_Font_Chooser(32,34,350,32); chooser->fonts(std::move(families));
    auto* note = new Fl_Box(32,94,455,65,"Type a family and press Enter, or open the dropdown.\nEscape cancels without changing the selection.");
    note->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    chooser->callback([](Fl_Widget* widget,void* context) { auto& chooser = *static_cast<Fl_Font_Chooser*>(widget); static_cast<Fl_Box*>(context)->copy_label(chooser.family().c_str()); },note);
    if (!chooser->fonts().empty()) chooser->value(0);
    window.end(); window.show();
    if (argc == 2 && std::string(argv[1]) == "--smoke") Fl::add_timeout(.1,[](void* p) { static_cast<Fl_Window*>(p)->hide(); },&window);
    return Fl::run();
}
