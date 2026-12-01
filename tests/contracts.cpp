// SPDX-License-Identifier: LGPL-2.1-or-later
#include <fltk_fontchooser/font_chooser.h>
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Hold_Browser.H>
#include <FL/Fl_RGB_Image.H>
#include <FL/Fl_PNG_Image.H>
#include <FL/fl_draw.H>
#include <FL/fl_ask.H>
#include <algorithm>
#include <filesystem>
#include <iostream>
#include <stdexcept>
namespace {
void require(bool value,const char* message) { if (!value) throw std::runtime_error(message); }
void key(Fl_Widget& widget,int code) { const int saved = Fl::e_keysym; Fl::e_keysym = code; widget.handle(FL_KEYDOWN); Fl::e_keysym = saved; }
struct Probe { std::string query; bool accept; bool invoked = false; std::string capture; };
// Invoke real popup search and keyboard paths from the menu's nested event loop.
void popup_action(void* context) {
    auto& probe = *static_cast<Probe*>(context); auto* menu = Fl::grab();
    if (!menu) { Fl::repeat_timeout(.02,popup_action,context); return; }
    Fl_Input* input = nullptr;
    for (int i = 0; i < menu->children(); ++i) if (auto* field = dynamic_cast<Fl_Input*>(menu->child(i))) input = field;
    if (!input) { Fl::repeat_timeout(.02,popup_action,context); return; }
    input->value(probe.query.c_str()); input->do_callback(); Fl::check();
    if (!probe.capture.empty()) {
        std::unique_ptr<Fl_RGB_Image> image(fl_capture_window(menu,0,0,menu->w(),menu->h()));
        require(image && fl_write_png(probe.capture.c_str(),image.get()) == 0,"Cannot capture popup");
    }
    probe.invoked = true; key(*menu,probe.accept ? FL_Enter : FL_Escape);
}
void outside_action(void* context) {
    auto* menu = Fl::grab();
    if (!menu) { Fl::repeat_timeout(.02,outside_action,context); return; }
    const int x = Fl::e_x_root, y = Fl::e_y_root;
    Fl::e_x_root = menu->x_root()-8; Fl::e_y_root = menu->y_root()-8;
    menu->handle(FL_PUSH); Fl::e_x_root = x; Fl::e_y_root = y;
}
}
int main(int argc,char** argv) {
    try {
        Fl::scheme("gtk+"); Fl_Double_Window window(520,260);
        auto* chooser = new Fl_Font_Chooser(24,30,270,30);
        std::vector<std::string> fonts{"Arial","Century","Liberation Serif","Liberation Sans","Z\xC3\xA9" "bra","A/B & @font"};
        for (int i = 0; i < 100; ++i) fonts.push_back("Family "+std::to_string(i));
        chooser->fonts(fonts); int callbacks = 0, paints = 0;
        auto history = std::make_shared<std::vector<std::string>>(); chooser->recent_history(history);
        auto* sibling = new Fl_Font_Chooser(24,90,270,30); sibling->fonts(fonts); sibling->recent_history(history);
        chooser->callback([](Fl_Widget*,void* p) { ++*static_cast<int*>(p); },&callbacks);
        chooser->preview([&](const std::string& name,int x,int y,int w,int h,Fl_Color ink) { ++paints; fl_color(ink); fl_font(FL_HELVETICA,17); fl_draw(name.c_str(),x,y,w,h,FL_ALIGN_LEFT|FL_ALIGN_INSIDE,nullptr,0); return true; });
        window.end(); window.show(); Fl::check();
        chooser->value(1); require(callbacks == 0 && chooser->family() == "Century","Setter emitted a callback");
        require(chooser->matches("liberation").size() == 2 && chooser->matches("Z\xC3\x89").size() == 1,"Unicode name filtering failed");
        bool invalid = false; try { chooser->fonts({"Repeated","Repeated"}); } catch (const std::invalid_argument&) { invalid = true; }
        require(invalid && chooser->family() == "Century","Invalid catalog damaged selection");
        chooser->input().value("arial"); require(chooser->commit_input() && callbacks == 1 && chooser->family() == "Arial","Typed family did not commit exactly once");
        require(sibling->recent_fonts().front() == "Arial" && sibling->value() == -1,"Shared MRU changed another view's selection");
        chooser->input().value("unknown font"); require(!chooser->commit_input() && callbacks == 1,"Unknown font committed"); chooser->cancel_input();
        require(std::string(chooser->input().value()) == "Arial","Cancelled query survived");
        chooser->recent_fonts({"Century","unknown","Century","Arial"}); require(chooser->recent_fonts().size() == 2 && callbacks == 1,"Recent catalog validation failed");
        const auto old_recent = chooser->recent_fonts();
        Probe cancel{"Liberation",false}; Fl::add_timeout(.03,popup_action,&cancel); chooser->popup(); Fl::remove_timeout(popup_action,&cancel);
        require(cancel.invoked && !chooser->popup_open() && !Fl::grab() && callbacks == 1 && chooser->family() == "Arial" && chooser->recent_fonts() == old_recent,"Popup cancellation changed committed state");
        Probe accept{"cent",true}; Fl::add_timeout(.03,popup_action,&accept); chooser->popup(); Fl::remove_timeout(popup_action,&accept);
        require(accept.invoked && callbacks == 2 && chooser->family() == "Century" && chooser->recent_fonts().front() == "Century","Search/Enter failed to commit catalog index");
        Fl::add_timeout(.03,outside_action); chooser->popup(); Fl::remove_timeout(outside_action);
        require(callbacks == 2 && chooser->family() == "Century","Outside click authored a font change");
        paints = 0;
        Probe capture{"",false}; if (argc == 2) { std::filesystem::create_directories(argv[1]); capture.capture = std::string(argv[1])+"/fonts-light.png"; }
        Fl::add_timeout(.03,popup_action,&capture); chooser->popup(); Fl::remove_timeout(popup_action,&capture);
        require(capture.invoked && paints > 0 && paints < 100,"Popup eagerly painted every family");
        Fl::background(36,39,43); Fl::background2(27,30,34); Fl::foreground(235,238,242);
        chooser->input().color(FL_BACKGROUND2_COLOR); chooser->input().textcolor(FL_FOREGROUND_COLOR); chooser->selection_color(fl_rgb_color(58,105,162));
        Probe dark{"",false}; if (argc == 2) dark.capture = std::string(argv[1])+"/fonts-dark.png";
        Fl::add_timeout(.03,popup_action,&dark); chooser->popup(); Fl::remove_timeout(popup_action,&dark);
        require(dark.invoked && callbacks == 2,"Dark popup altered state");
        // Host teardown during a nested popup must release native grabs/callbacks.
        struct Removal { Fl_Double_Window* window; Fl_Font_Chooser* chooser; } removal{&window,chooser};
        Fl::add_timeout(.03,[](void* p) { auto& value = *static_cast<Removal*>(p); value.window->remove(value.chooser); delete value.chooser; },&removal);
        chooser->popup(); require(!Fl::grab() && callbacks == 2,"Host teardown leaked a grab or callback");
        window.hide(); std::cout << "PASS search, literal UTF-8 names, commits/cancel, recent fonts, visible rows, themes and host teardown\n"; return 0;
    } catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
