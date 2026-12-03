// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_fontchooser/font_chooser.h>
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Input_Choice.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Hold_Browser.H>
#include <FL/Fl_RGB_Image.H>
#include <FL/Fl_PNG_Image.H>
#include <FL/fl_draw.H>
#include <FL/fl_ask.H>
#include <algorithm>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <array>
#ifdef _WIN32
#define NOMINMAX
#include <FL/platform.H>
#endif
namespace {
void require(bool value,const char* message) { if (!value) throw std::runtime_error(message); }
void key(Fl_Widget& widget,int code) { const int saved = Fl::e_keysym; Fl::e_keysym = code; widget.handle(FL_KEYDOWN); Fl::e_keysym = saved; }
struct Probe { std::string query; bool accept; bool invoked = false; std::string capture; bool hover = false; Fl_Window* parent = nullptr; };
std::array<unsigned char,3> pixel(const Fl_RGB_Image& image,const Fl_Window& window,int x,int y) {
    const int px = x*image.data_w()/window.w(), py = y*image.data_h()/window.h();
    const int stride = image.ld() ? image.ld() : image.data_w()*image.d();
    const auto* at = reinterpret_cast<const unsigned char*>(image.data()[0])+py*stride+px*image.d();
    return {at[0],at[1],at[2]};
}
void move(Fl_Window& window,int x,int y) {
    const int old_x = Fl::e_x, old_y = Fl::e_y, old_rx = Fl::e_x_root, old_ry = Fl::e_y_root;
    Fl::e_x = x; Fl::e_y = y; Fl::e_x_root = window.x_root()+x; Fl::e_y_root = window.y_root()+y;
    window.handle(FL_MOVE); Fl::flush();
    Fl::e_x = old_x; Fl::e_y = old_y; Fl::e_x_root = old_rx; Fl::e_y_root = old_ry;
}
void cursor(Fl_Window& window,bool text) {
#ifdef _WIN32
    const auto native = fl_xid(&window);
    SendMessage(native,WM_SETCURSOR,reinterpret_cast<WPARAM>(native),MAKELPARAM(HTCLIENT,WM_MOUSEMOVE));
    require(GetCursor() == LoadCursor(nullptr,text ? IDC_IBEAM : IDC_ARROW),"Popup cursor did not match editable/list region");
#else
    (void)window; (void)text;
#endif
}
// Invoke real popup search and keyboard paths from the menu's nested event loop.
void popup_action(void* context) {
    auto& probe = *static_cast<Probe*>(context); auto* menu = Fl::grab();
    if (!menu) { Fl::repeat_timeout(.02,popup_action,context); return; }
    Fl_Input* input = nullptr;
    for (int i = 0; i < menu->children(); ++i) if (auto* field = dynamic_cast<Fl_Input*>(menu->child(i))) input = field;
    if (!input) { Fl::repeat_timeout(.02,popup_action,context); return; }
    input->value(probe.query.c_str()); input->do_callback(); Fl::check();
    if (probe.parent) {
        require(Fl::modal() == menu,"Font popup did not become the active modal");
#ifdef _WIN32
        // Native ownership keeps the menu above the parent even after raising it.
        require(GetWindow(fl_xid(menu),GW_OWNER) == fl_xid(probe.parent),"Font popup has no native modal owner");
        SetWindowPos(fl_xid(probe.parent),HWND_TOP,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
        auto above = GetWindow(fl_xid(probe.parent),GW_HWNDPREV);
        while (above && above != fl_xid(menu)) above = GetWindow(above,GW_HWNDPREV);
        require(above == fl_xid(menu),"Font popup fell behind its modal owner");
#endif
    }
    if (probe.hover) {
        Fl_Hold_Browser* list = nullptr;
        for (int i = 0; i < menu->children(); ++i) if (auto* browser = dynamic_cast<Fl_Hold_Browser*>(menu->child(i))) list = browser;
        require(list && list->size() > 2,"Hover fixture has no visible list");
        const int row = list->value() == 1 ? 2 : 1;
        const int px = list->x()+4, py = list->y()+17+(row-1)*34-list->vposition();
        const auto selected = list->value();
        move(*menu,input->x()+12,input->y()+12); cursor(*menu,true);
        std::unique_ptr<Fl_RGB_Image> before(fl_capture_window(menu,0,0,menu->w(),menu->h()));
        move(*menu,px+6,py); cursor(*menu,false);
        std::unique_ptr<Fl_RGB_Image> after(fl_capture_window(menu,0,0,menu->w(),menu->h()));
        require(before && after && pixel(*before,*menu,px,py) != pixel(*after,*menu,px,py),"Font hover produced no visible row accent");
        require(list->value() == selected,"Hover changed the candidate selection");
        move(*menu,10,input->y()+input->h()+3);
        std::unique_ptr<Fl_RGB_Image> cleared(fl_capture_window(menu,0,0,menu->w(),menu->h()));
        require(cleared && pixel(*cleared,*menu,px,py) == pixel(*before,*menu,px,py),"Leaving font row retained stale hover ink");
        move(*menu,px+6,py);
    }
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
        auto* native_size = new Fl_Input_Choice(24,150,270,30);
        window.end(); window.show(); Fl::check();
        require(chooser->input().x()-chooser->x() == native_size->input()->x()-native_size->x() &&
                chooser->input().h() == native_size->input()->h() &&
                chooser->child(1)->w() == native_size->menubutton()->w(),
                "Font chooser geometry differs from the native compound input");
        // Inspect only the inner button region: border pixels cannot hide a missing glyph.
        auto* arrow = dynamic_cast<Fl_Button*>(chooser->child(1)); require(arrow,"Missing dropdown button");
        std::unique_ptr<Fl_RGB_Image> initial(fl_capture_window(&window,0,0,window.w(),window.h()));
        auto glyph_pixels = [&](const Fl_RGB_Image& image) {
            unsigned char r,g,b; Fl::get_color(arrow->labelcolor(),r,g,b); int glyph = 0;
            for (int y = arrow->y()+4; y < arrow->y()+arrow->h()-4; ++y) for (int x = arrow->x()+4; x < arrow->x()+arrow->w()-4; ++x)
                if (pixel(image,window,x,y) == std::array<unsigned char,3>{r,g,b}) ++glyph;
            return glyph;
        };
        require(glyph_pixels(*initial) > 2,"Dropdown glyph disappeared inside its native button");
        chooser->value(1); require(callbacks == 0 && chooser->family() == "Century","Setter emitted a callback");
        chooser->input().redraw(); Fl::check();
        std::unique_ptr<Fl_RGB_Image> edited(fl_capture_window(&window,0,0,window.w(),window.h()));
        require(edited && glyph_pixels(*edited) > 2,"Editing the field erased the undamaged dropdown arrow");
        require(chooser->matches("liberation").size() == 2 && chooser->matches("Z\xC3\x89").size() == 1,"Unicode name filtering failed");
        bool invalid = false; try { chooser->fonts({"Repeated","Repeated"}); } catch (const std::invalid_argument&) { invalid = true; }
        require(invalid && chooser->family() == "Century","Invalid catalog damaged selection");
        chooser->input().value("arial"); require(chooser->commit_input() && callbacks == 1 && chooser->family() == "Arial","Typed family did not commit exactly once");
        require(sibling->recent_fonts().front() == "Arial" && sibling->value() == -1,"Shared MRU changed another view's selection");
        chooser->input().value("unknown font"); require(!chooser->commit_input() && callbacks == 1,"Unknown font committed"); chooser->cancel_input();
        require(std::string(chooser->input().value()) == "Arial","Cancelled query survived");
        chooser->recent_fonts({"Century","unknown","Century","Arial"}); require(chooser->recent_fonts().size() == 2 && callbacks == 1,"Recent catalog validation failed");
        const auto old_recent = chooser->recent_fonts();
        Probe pressed{"",false}; Fl::add_timeout(.03,popup_action,&pressed);
        const int old_button = Fl::e_keysym; Fl::e_keysym = FL_Button+FL_LEFT_MOUSE;
        arrow->handle(FL_PUSH); arrow->handle(FL_DRAG); arrow->handle(FL_RELEASE); Fl::e_keysym = old_button;
        Fl::remove_timeout(popup_action,&pressed);
        require(pressed.invoked && !arrow->value() && callbacks == 1 && chooser->recent_fonts() == old_recent,
                "Dropdown press did not open or cancellation/release invoked a command");
        Probe cancel{"Liberation",false}; Fl::add_timeout(.03,popup_action,&cancel); chooser->popup(); Fl::remove_timeout(popup_action,&cancel);
        require(cancel.invoked && !chooser->popup_open() && !Fl::grab() && callbacks == 1 && chooser->family() == "Arial" && chooser->recent_fonts() == old_recent,"Popup cancellation changed committed state");
        Probe accept{"cent",true}; Fl::add_timeout(.03,popup_action,&accept); chooser->popup(); Fl::remove_timeout(popup_action,&accept);
        require(accept.invoked && callbacks == 2 && chooser->family() == "Century" && chooser->recent_fonts().front() == "Century","Search/Enter failed to commit catalog index");
        Fl::add_timeout(.03,outside_action); chooser->popup(); Fl::remove_timeout(outside_action);
        require(callbacks == 2 && chooser->family() == "Century","Outside click authored a font change");
        paints = 0;
        Probe capture{"",false}; if (argc == 2) { std::filesystem::create_directories(argv[1]); capture.capture = std::string(argv[1])+"/fonts-light.png"; }
        capture.hover = true;
        Fl::add_timeout(.03,popup_action,&capture); chooser->popup(); Fl::remove_timeout(popup_action,&capture);
        require(capture.invoked && paints > 0 && paints < 100,"Popup eagerly painted every family");
        {
            Fl_Double_Window parent(520,540,"Synthetic modal font dialog");
            auto* control = new Fl_Font_Chooser(24,30,270,30); control->fonts(fonts);
            parent.end(); parent.set_modal(); parent.show(); Fl::check();
            Probe nested{"Liberation",false}; nested.parent = &parent;
            Fl::add_timeout(.05,popup_action,&nested); control->popup(); Fl::remove_timeout(popup_action,&nested);
            require(nested.invoked && Fl::modal() == &parent && !Fl::grab(),"Font popup did not restore its parent modal");
            parent.hide();
        }
        Fl::background(36,39,43); Fl::background2(27,30,34); Fl::foreground(235,238,242);
        chooser->input().color(FL_BACKGROUND2_COLOR); chooser->input().textcolor(FL_FOREGROUND_COLOR); chooser->selection_color(fl_rgb_color(58,105,162));
        Probe dark{"",false}; if (argc == 2) dark.capture = std::string(argv[1])+"/fonts-dark.png";
        dark.hover = true;
        Fl::add_timeout(.03,popup_action,&dark); chooser->popup(); Fl::remove_timeout(popup_action,&dark);
        require(dark.invoked && callbacks == 2,"Dark popup altered state");
        // Expanded dialog presentation shares catalog indexes and commit semantics.
        window.begin(); auto* expanded = new Fl_Font_Chooser(310,10,190,220); window.end();
        expanded->fonts(fonts); expanded->expanded(true); expanded->value(1);
        int expanded_commits = 0;
        expanded->callback([](Fl_Widget*,void* p) { ++*static_cast<int*>(p); },&expanded_commits);
        auto* list = dynamic_cast<Fl_Hold_Browser*>(expanded->child(2));
        require(expanded->expanded() && list && list->visible_r() && !expanded->child(1)->visible(),"Expanded family list retained a dropdown arrow");
        expanded->input().take_focus(); key(expanded->input(),FL_Down);
        require(list->contains(Fl::focus()) && !expanded->popup_open(),"Expanded Down did not focus the native list");
        for (int row = 1; row <= list->size(); ++row) if (std::string_view(list->text(row)) == "Arial") list->value(row);
        list->do_callback();
        require(expanded_commits == 1 && expanded->family() == "Arial","Expanded list did not commit the original catalog index once");
        expanded->expanded(false);
        require(!list->visible_r() && expanded->child(1)->visible() && expanded_commits == 1,"Mode change authored a font or retained its list");
        window.remove(expanded); delete expanded;
        // Host teardown during a nested popup must release native grabs/callbacks.
        struct Removal { Fl_Double_Window* window; Fl_Font_Chooser* chooser; } removal{&window,chooser};
        Fl::add_timeout(.03,[](void* p) { auto& value = *static_cast<Removal*>(p); value.window->remove(value.chooser); delete value.chooser; },&removal);
        chooser->popup(); require(!Fl::grab() && callbacks == 2,"Host teardown leaked a grab or callback");
        window.hide(); std::cout << "PASS search, literal UTF-8 names, commits/cancel, recent fonts, visible rows, themes and host teardown\n"; return 0;
    } catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
