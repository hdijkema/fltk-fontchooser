// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_fontchooser/font_chooser.h>
#include <FL/Fl.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Hold_Browser.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Menu_Window.H>
#include <FL/fl_draw.H>
#include <FL/fl_utf8.h>
#include <algorithm>
#include <map>
#include <stdexcept>

namespace {
// FLTK's Unicode mapping keeps filtering independent of the process locale.
std::string folded(const std::string& value) {
    std::string result;
    const char* at = value.data(); const char* end = at + value.size();
    while (at < end) {
        int length = 0; const auto code = fl_utf8decode(at, end, &length);
        if (length <= 0) break;
        char bytes[8]; const int count = fl_utf8encode(fl_tolower(code), bytes);
        result.append(bytes, count); at += length;
    }
    return result;
}
// Native preview is sufficient for standalone users; an engine host can override
// it with exact face rendering. Only visible browser rows reach this function.
Fl_Font native_face(const std::string& name) {
    static const auto faces = [] {
        std::map<std::string, Fl_Font> result;
        const auto count = Fl::set_fonts();
        for (Fl_Font i = 0; i < count; ++i) { int flags = 0; const auto* label = Fl::get_font_name(i, &flags); if (label && !flags) result.emplace(label, i); }
        return result;
    }();
    const auto found = faces.find(name); return found == faces.end() ? FL_HELVETICA : found->second;
}
struct Popup;
struct List;
// Retain the native button box/pressed state, using FLTK's actual choice glyph
// instead of a label symbol which may be absent from a font or symbol table.
struct Arrow : Fl_Button {
    Arrow(int x,int y,int w,int h) : Fl_Button(x,y,w,h) { box(FL_FLAT_BOX); }
    void draw() override {
        Fl_Button::draw();
        fl_draw_arrow(Fl_Rect(x(),y(),w(),h()),FL_ARROW_CHOICE,FL_ORIENT_NONE,active_r() ? labelcolor() : fl_inactive(labelcolor()));
    }
    int handle(int event) override {
        if ((event == FL_ENTER || event == FL_MOVE) && window()) window()->cursor(FL_CURSOR_ARROW);
        // Native dropdowns open on press, rather than a command-button release.
        if (event == FL_PUSH && active_r() && Fl::event_button() == FL_LEFT_MOUSE) {
            if (Fl::visible_focus()) take_focus();
            do_callback(); return 1;
        }
        if (event == FL_DRAG || event == FL_RELEASE) return 1;
        return Fl_Button::handle(event);
    }
};
struct Entry : Fl_Input {
    Fl_Font_Chooser& owner;
    Entry(int x, int y, int w, int h, Fl_Font_Chooser& host) : Fl_Input(x,y,w,h), owner(host) {}
    int handle(int event) override {
        if (event == FL_KEYDOWN) {
            if (Fl::event_key() == FL_Down || Fl::event_key() == FL_F + 4) {
                if (owner.expanded()) owner.child(2)->take_focus();
                else owner.popup(std::string(value()) != owner.family());
                return 1;
            }
            if (Fl::event_key() == FL_Escape) { owner.cancel_input(); return 1; }
            if (Fl::event_key() == FL_Enter || Fl::event_key() == FL_KP_Enter) { owner.commit_input(); return 1; }
        }
        return Fl_Input::handle(event);
    }
};
}
struct Fl_Font_Chooser::Data {
    Fl_Font_Chooser& owner;
    Entry* field;
    Fl_Button* arrow;
    Fl_Hold_Browser* list;
    std::vector<int> list_indexes;
    bool expanded = false;
    std::vector<std::string> families;
    std::shared_ptr<std::vector<std::string>> recent = std::make_shared<std::vector<std::string>>();
    int selected = -1;
    Preview draw;
    Popup* active = nullptr;
    std::string recent_label = "Recent fonts", all_label = "All fonts", empty_label = "No matching fonts";
    explicit Data(Fl_Font_Chooser& widget) : owner(widget) {}
    void remember(const std::string& name) {
        auto& names = *recent;
        names.erase(std::remove(names.begin(),names.end(),name),names.end()); names.insert(names.begin(), name); if (names.size() > 6) names.resize(6);
    }
};
namespace {
struct List : Fl_Hold_Browser {
    Fl_Font_Chooser::Preview painter;
    int hovered = 0;
    List(int x, int y, int w, int h) : Fl_Hold_Browser(x,y,w,h) { textsize(17); has_scrollbar(VERTICAL); when(FL_WHEN_RELEASE_ALWAYS); }
    int item_height(void*) const override { return 34; }
    int item_width(void*) const override { return std::max(0, w() - 24); }
    // Hover owns only paint state; native selection, MRU and callbacks stay intact.
    void hover(int px,int py) {
        int bx,by,bw,bh; bbox(bx,by,bw,bh);
        int line = 0;
        if (px >= bx && px < bx+bw && py >= by && py < by+bh) {
            line = (py-by+vposition())/34+1; if (line > size()) line = 0;
        }
        if (line == hovered) return;
        const auto old = hovered; hovered = line;
        if (old > 0) redraw_line(item_at(old));
        if (hovered > 0) redraw_line(item_at(hovered));
    }
    void reset_hover() { hover(-1,-1); }
    void item_draw(void* item, int x, int y, int w, int h) const override {
        const std::string name = item_text(item);
        const auto background = item_selected(item) ? selection_color() : lineno(item) == hovered ? fl_color_average(selection_color(),color(),.18f) : color();
        const auto ink = fl_contrast(textcolor(),background);
        fl_push_clip(x,y,w,h);
        fl_color(background); fl_rectf(x,y,w,h);
        bool drawn = false;
        if (painter) { try { drawn = painter(name,x+8,y,w-16,h,ink); } catch (...) {} }
        if (!drawn) { fl_color(ink); fl_font(native_face(name),17); fl_draw(name.c_str(),x+8,y,w-16,h,FL_ALIGN_LEFT | FL_ALIGN_INSIDE,nullptr,0); }
        fl_pop_clip();
    }
};
struct Popup : Fl_Menu_Window {
    Fl_Font_Chooser& owner;
    Fl_Input* search;
    List *all, *recent;
    Fl_Box *heading, *recent_heading, *empty;
    std::vector<int> indexes, recent_indexes;
    int action = 0, selected = -1;
    int maximum_height;
    // Parent-owned native controls share one private query and catalog-index map.
    Popup(Fl_Font_Chooser& chooser, int x, int y, int w, int h,
          const std::string& recent_caption, const std::string& all_caption, const std::string& empty_caption,
          Fl_Font_Chooser::Preview paint) : Fl_Menu_Window(x,y,w,h), owner(chooser), maximum_height(h) {
        // Match FLTK's own menus: a normal Menu_Window is not modal by itself.
        // Native transient ownership keeps it above the active dialog.
        set_modal(); clear_border(); box(FL_BORDER_BOX); color(owner.color());
        search = new Fl_Input(8,8,w-16,28); search->when(FL_WHEN_CHANGED);
        search->box(owner.box()); search->textfont(owner.input().textfont()); search->textsize(owner.input().textsize()); search->cursor_color(owner.input().cursor_color());
        recent_heading = new Fl_Box(8,42,w-16,22); recent_heading->copy_label(recent_caption.c_str());
        recent = new List(4,66,w-8,34); recent->painter = paint;
        heading = new Fl_Box(8,104,w-16,22); heading->copy_label(all_caption.c_str());
        all = new List(4,130,w-8,h-134); all->painter = std::move(paint);
        empty = new Fl_Box(8,80,w-16,48); empty->copy_label(empty_caption.c_str()); empty->hide();
        const auto face = owner.input().textfont();
        const auto heading_face = face <= FL_COURIER_BOLD_ITALIC ? face | FL_BOLD : face;
        for (auto* box : {heading,recent_heading}) { box->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE); box->labelfont(heading_face); box->labelsize(std::max(8,owner.input().textsize()-1)); }
        for (auto* list : {recent,all}) { list->box(FL_NO_BOX); list->color(owner.input().color()); list->textcolor(owner.input().textcolor()); list->selection_color(owner.selection_color()); }
        search->color(owner.input().color()); search->textcolor(owner.input().textcolor()); search->selection_color(owner.selection_color());
        heading->labelcolor(owner.input().textcolor()); recent_heading->labelcolor(owner.input().textcolor()); empty->labelcolor(owner.input().textcolor());
        search->callback([](Fl_Widget*,void* p) { static_cast<Popup*>(p)->filter(); },this);
        auto accept = [](Fl_Widget* widget, void* p) { auto& popup = *static_cast<Popup*>(p); auto* list = static_cast<List*>(widget); const auto& values = list == popup.all ? popup.indexes : popup.recent_indexes; if (list->value() > 0) { popup.selected = values.at(list->value()-1); popup.dismiss(1); } };
        all->callback(accept,this); recent->callback(accept,this);
        callback([](Fl_Widget*,void* p) { static_cast<Popup*>(p)->dismiss(2); },this);
        end();
    }
    void dismiss(int result) { action = result; hide(); }
    // Query changes affect only candidate rows. The committed family remains in
    // the owner until a deliberate click/Enter commits one original catalog index.
    void filter() {
        all->reset_hover(); recent->reset_hover();
        indexes = owner.matches(search->value()); all->clear(); recent->clear(); recent_indexes.clear();
        for (int index : indexes) all->add(owner.fonts()[index].c_str());
        if (!search->value()[0]) {
            for (const auto& name : owner.recent_fonts()) {
                const auto at = std::find(owner.fonts().begin(),owner.fonts().end(),name);
                if (at != owner.fonts().end()) { recent_indexes.push_back(static_cast<int>(at-owner.fonts().begin())); recent->add(name.c_str()); }
            }
        }
        int top = 42;
        if (!recent_indexes.empty()) { recent_heading->show(); recent->show(); recent_heading->position(8,top); top += 24; const int height = std::min(static_cast<int>(recent_indexes.size()),3)*34; recent->resize(4,top,w()-8,height); top += height+6; }
        else { recent_heading->hide(); recent->hide(); }
        heading->position(8,top); top += 24;
        const auto desired = std::min(maximum_height,std::max(128,top+std::max(48,std::min(static_cast<int>(indexes.size()),10)*34)+4));
        size(w(),desired); all->resize(4,top,w()-8,std::max(34,h()-top-4));
        int sx,sy,sw,sh; Fl::screen_work_area(sx,sy,sw,sh,Fl::screen_num(x(),y()));
        position(x(),std::clamp(y(),sy,std::max(sy,sy+sh-h())));
        empty->position(8,top); if (indexes.empty()) empty->show(); else empty->hide();
        if (!indexes.empty()) { const auto found = std::find(indexes.begin(),indexes.end(),owner.value()); all->value(found == indexes.end() ? 1 : static_cast<int>(found-indexes.begin())+1); all->make_visible(all->value()); }
        redraw();
    }
    // Keyboard changes candidates only; outside/Escape cancel without authoring.
    int handle(int event) override {
        if (event == FL_PUSH && (Fl::event_x_root() < x() || Fl::event_x_root() >= x()+w() || Fl::event_y_root() < y() || Fl::event_y_root() >= y()+h())) { dismiss(2); return 1; }
        if (event == FL_KEYDOWN || event == FL_SHORTCUT) {
            const auto key = Fl::event_key();
            if (key == FL_Escape) { dismiss(2); return 1; }
            if (key == FL_Enter || key == FL_KP_Enter) { if (all->value() > 0) { selected = indexes.at(all->value()-1); dismiss(1); } return 1; }
            int delta = 0;
            if (key == FL_Up) delta = -1; else if (key == FL_Down) delta = 1; else if (key == FL_Page_Up) delta = -8; else if (key == FL_Page_Down) delta = 8;
            if (delta && !indexes.empty()) { all->value(std::clamp(all->value()+delta,1,static_cast<int>(indexes.size()))); all->make_visible(all->value()); return 1; }
            return search->handle(event);
        }
        const int handled = Fl_Menu_Window::handle(event);
        if (!shown()) return handled;
        if (event == FL_ENTER || event == FL_MOVE || event == FL_PUSH || event == FL_DRAG || event == FL_RELEASE || event == FL_MOUSEWHEEL) {
            const int px = Fl::event_x_root()-x_root(), py = Fl::event_y_root()-y_root();
            const bool editing = px >= search->x() && px < search->x()+search->w() && py >= search->y() && py < search->y()+search->h();
            cursor(editing ? FL_CURSOR_INSERT : FL_CURSOR_ARROW);
            all->hover(px,py); if (recent->visible_r()) recent->hover(px,py);
            return event == FL_ENTER || event == FL_MOVE ? 1 : handled;
        }
        if (event == FL_LEAVE) { all->reset_hover(); recent->reset_hover(); cursor(FL_CURSOR_ARROW); }
        return handled;
    }
};
}

Fl_Font_Chooser::Fl_Font_Chooser(int x,int y,int w,int h,const char* label) : Fl_Group(x,y,w,h,label), data_(std::make_unique<Data>(*this)) {
    align(FL_ALIGN_LEFT); box(FL_DOWN_BOX);
    data_->field = new Entry(x,y,std::max(1,w-24),h,*this);
    data_->field->box(FL_FLAT_BOX);
    data_->arrow = new Arrow(x+w-24,y,24,h);
    data_->arrow->callback([](Fl_Widget*,void* p) { static_cast<Fl_Font_Chooser*>(p)->popup(); },this);
    data_->list = new Fl_Hold_Browser(x,y+26,w,std::max(1,h-26));
    data_->list->format_char(0); data_->list->hide();
    data_->list->callback([](Fl_Widget*,void* p) {
        auto& self = *static_cast<Fl_Font_Chooser*>(p); auto& d = *self.data_;
        const auto row = d.list->value();
        if (row < 1 || row > static_cast<int>(d.list_indexes.size())) return;
        self.value(d.list_indexes[static_cast<std::size_t>(row-1)]);
        d.remember(self.family()); self.set_changed(); self.do_callback();
    },this);
    data_->field->callback([](Fl_Widget*,void* p) {
        auto& self = *static_cast<Fl_Font_Chooser*>(p);
        if (self.expanded()) self.commit_input();
    },this);
    data_->field->when(FL_WHEN_CHANGED);
    selection_color(FL_SELECTION_COLOR); end(); resize(x,y,w,h);
}
Fl_Font_Chooser::~Fl_Font_Chooser() { if (data_->active) { data_->active->action = 2; data_->active->hide(); } }
void Fl_Font_Chooser::fonts(std::vector<std::string> families) {
    if (data_->active) throw std::logic_error("Cannot replace fonts during a popup");
    for (std::size_t i = 0; i < families.size(); ++i) if (families[i].empty() || std::find(families.begin(),families.begin()+i,families[i]) != families.begin()+i) throw std::invalid_argument("Font names must be nonempty and unique");
    data_->families = std::move(families); value(-1);
    data_->list->clear(); data_->list_indexes = matches("");
    for (auto index : data_->list_indexes) data_->list->add(data_->families[static_cast<std::size_t>(index)].c_str());
}
const std::vector<std::string>& Fl_Font_Chooser::fonts() const { return data_->families; }
int Fl_Font_Chooser::value() const { return data_->selected; }
void Fl_Font_Chooser::value(int index) { if (index < -1 || index >= static_cast<int>(data_->families.size())) throw std::out_of_range("Invalid font selection"); data_->selected = index; cancel_input(); }
std::string Fl_Font_Chooser::family() const { return data_->selected < 0 ? std::string{} : data_->families[data_->selected]; }
Fl_Input& Fl_Font_Chooser::input() { return *data_->field; }
void Fl_Font_Chooser::preview(Preview draw) { data_->draw = std::move(draw); }
const std::vector<std::string>& Fl_Font_Chooser::recent_fonts() const { return *data_->recent; }
void Fl_Font_Chooser::recent_history(std::shared_ptr<std::vector<std::string>> history) { if (!history) throw std::invalid_argument("Font history must not be null"); data_->recent = std::move(history); }
void Fl_Font_Chooser::recent_fonts(std::vector<std::string> families) {
    auto& recent = *data_->recent;
    recent.clear(); for (const auto& name : families) if (recent.size() < 6 && std::find(data_->families.begin(),data_->families.end(),name) != data_->families.end() && std::find(recent.begin(),recent.end(),name) == recent.end()) recent.push_back(name);
}
void Fl_Font_Chooser::captions(std::string recent,std::string all,std::string empty) { data_->recent_label = std::move(recent); data_->all_label = std::move(all); data_->empty_label = std::move(empty); }
bool Fl_Font_Chooser::popup_open() const { return data_->active != nullptr; }
std::vector<int> Fl_Font_Chooser::matches(const std::string& query) const {
    const auto text = folded(query); std::vector<int> result;
    for (std::size_t i = 0; i < data_->families.size(); ++i) if (folded(data_->families[i]).find(text) != std::string::npos) result.push_back(static_cast<int>(i));
    std::stable_sort(result.begin(),result.end(),[&](int a,int b) { return folded(data_->families[a]) < folded(data_->families[b]); });
    return result;
}
bool Fl_Font_Chooser::commit_input() {
    const auto text = folded(data_->field->value()); const auto indexes = matches("");
    for (int index : indexes) if (folded(data_->families[index]) == text) { value(index); data_->remember(family()); set_changed(); do_callback(); return true; }
    return false;
}
void Fl_Font_Chooser::cancel_input() {
    data_->field->value(family().c_str());
    int row = 0;
    for (std::size_t i = 0; i < data_->list_indexes.size(); ++i) if (data_->list_indexes[i] == value()) row = static_cast<int>(i)+1;
    data_->list->value(row); if (row) data_->list->middleline(row);
}
// Expanded mode reuses native input/browser controls, without a second catalog or
// popup event loop. Selection stays in original catalog coordinates.
void Fl_Font_Chooser::expanded(bool visible) {
    if (data_->active) throw std::logic_error("Cannot change font presentation during a popup");
    data_->expanded = visible;
    if (visible) { data_->arrow->hide(); data_->list->show(); data_->field->box(FL_DOWN_BOX); }
    else { data_->arrow->show(); data_->list->hide(); data_->field->box(FL_FLAT_BOX); }
    resize(x(),y(),w(),h()); redraw();
}
bool Fl_Font_Chooser::expanded() const { return data_->expanded; }
// Like a native menu, the stack popup outlives its nested wait. A tracker prevents
// touching the chooser if a host timer destroys it while the menu is open.
void Fl_Font_Chooser::popup(bool filter_input) {
    if (data_->active || !active_r() || !visible_r() || !window()) return;
    Fl_Widget_Tracker alive(this), old_focus(Fl::focus()), old_grab(Fl::grab()); auto* previous = Fl_Group::current();
    const int anchor_x = window()->x_root()+x(), anchor_y = window()->y_root()+y();
    int sx,sy,sw,sh; Fl::screen_work_area(sx,sy,sw,sh,Fl::screen_num(anchor_x,anchor_y));
    const int width = std::min(std::max(w(),340),sw), height = std::min(500,sh);
    const int px = std::clamp(anchor_x,sx,sx+sw-width);
    const auto rows = filter_input ? matches(data_->field->value()).size() : data_->families.size();
    const auto recents = filter_input && data_->field->value()[0] ? 0 : std::min(3,static_cast<int>(data_->recent->size()));
    const int expected = std::min(height,std::max(128,70+std::max(48,std::min(static_cast<int>(rows),10)*34)+(recents ? recents*34+30 : 0)));
    const int py = anchor_y+h()+expected <= sy+sh ? anchor_y+h() : std::max(sy,anchor_y-expected);
    Popup menu(*this,px,py,width,height,data_->recent_label,data_->all_label,data_->empty_label,data_->draw);
    Fl_Group::current(previous); data_->active = &menu;
    const auto restore = [&] {
        if (!Fl::grab() || Fl::grab() == &menu) Fl::grab(old_grab.deleted() ? nullptr : static_cast<Fl_Window*>(old_grab.widget()));
        menu.hide();
        if (!alive.deleted()) data_->active = nullptr;
        if (!old_focus.deleted()) old_focus.widget()->take_focus();
    };
    try {
        menu.search->value(filter_input ? data_->field->value() : ""); menu.filter();
        menu.show(); menu.search->take_focus(); Fl::grab(&menu);
        // Timer/host callbacks can dismiss without another native input message.
        while (!alive.deleted() && !menu.action && menu.shown()) Fl::wait(.05);
    } catch (...) { restore(); throw; }
    restore();
    if (alive.deleted()) return;
    if (menu.action == 1) { value(menu.selected); data_->remember(family()); set_changed(); do_callback(); }
    else cancel_input();
}
// Match the native Input_Choice's inset field and 20-pixel arrow geometry.
void Fl_Font_Chooser::resize(int x,int y,int w,int h) {
    Fl_Group::resize(x,y,w,h);
    if (data_->expanded) {
        data_->field->resize(x,y,w,24); data_->list->resize(x,y+24,w,std::max(1,h-24)); return;
    }
    const int dx = Fl::box_dx(box()), dy = Fl::box_dy(box());
    const int width = std::max(1,w-Fl::box_dw(box())), height = std::max(1,h-Fl::box_dh(box()));
    const int arrow = std::min(20,width);
    data_->field->resize(x+dx,y+dy,std::max(1,width-arrow),height);
    data_->arrow->resize(x+dx+width-arrow,y+dy,arrow,height);
}
// The field owns the only frame; the arrow shares its fill and native glyph.
void Fl_Font_Chooser::draw() {
    if (data_->expanded) { draw_label(); draw_children(); return; }
    if (data_->arrow->color() != data_->field->color() || data_->arrow->labelcolor() != data_->field->textcolor()) {
        data_->arrow->color(data_->field->color());
        data_->arrow->labelcolor(data_->field->textcolor());
        data_->arrow->redraw();
    }
    if (damage() & ~FL_DAMAGE_CHILD) {
        draw_box(Fl::scheme() ? FL_UP_BOX : box(),data_->field->color());
        draw_label();
    }
    draw_children();
}
int Fl_Font_Chooser::handle(int event) {
    if ((event == FL_HIDE || event == FL_DEACTIVATE) && data_->active) data_->active->action = 2;
    const auto handled = Fl_Group::handle(event);
    if (data_->expanded && window() && (event == FL_MOVE || event == FL_ENTER))
        window()->cursor(Fl::event_inside(data_->field) ? FL_CURSOR_INSERT : FL_CURSOR_ARROW);
    return handled;
}
