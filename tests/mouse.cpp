// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_fontchooser/font_chooser.h>
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Hold_Browser.H>
#include <FL/Fl_Input.H>
#include <iostream>
#include <stdexcept>
namespace {
void require(bool value,const char* message) { if(!value) throw std::runtime_error(message); }
struct Probe {
    std::string family,query;
    bool preselect=false,invoked=false,accepted=false;
    std::string error;
    // Click through the real popup/browser dispatch, never its callback directly.
    static void click(void* context) {
        auto& probe=*static_cast<Probe*>(context);
        auto* menu=Fl::grab();
        if(!menu) { Fl::repeat_timeout(.01,click,context); return; }
        try {
            Fl_Input* query=nullptr; Fl_Hold_Browser* list=nullptr;
            for(int i=0;i<menu->children();++i) {
                if(auto* field=dynamic_cast<Fl_Input*>(menu->child(i))) query=field;
                if(auto* browser=dynamic_cast<Fl_Hold_Browser*>(menu->child(i))) list=browser;
            }
            require(query && list,"Popup controls missing");
            query->value(probe.query.c_str()); query->do_callback();
            int row=0;
            for(int i=1;i<=list->size();++i) if(probe.family==list->text(i)) row=i;
            require(row>0,"Target family missing");
            if(probe.preselect) list->value(row);
            list->middleline(row); Fl::flush();
            const int x=list->x()+16,y=list->y()+(row-1)*34-list->vposition()+17;
            require(y>=list->y() && y<list->y()+list->h(),"Target row not visible");
            const int ox=Fl::e_x,oy=Fl::e_y,rx=Fl::e_x_root,ry=Fl::e_y_root;
            const int key=Fl::e_keysym,state=Fl::e_state,clicks=Fl::e_clicks;
            Fl::e_x=x; Fl::e_y=y; Fl::e_x_root=menu->x_root()+x; Fl::e_y_root=menu->y_root()+y;
            Fl::e_keysym=FL_Button+FL_LEFT_MOUSE; Fl::e_state=FL_BUTTON1; Fl::e_clicks=0;
            Fl::handle(FL_PUSH,menu); Fl::e_state=0; Fl::handle(FL_RELEASE,menu);
            Fl::e_x=ox; Fl::e_y=oy; Fl::e_x_root=rx; Fl::e_y_root=ry;
            Fl::e_keysym=key; Fl::e_state=state; Fl::e_clicks=clicks;
            probe.accepted=!menu->shown();
        } catch(const std::exception& error) { probe.error=error.what(); }
        probe.invoked=true;
        // Bound a failed acceptance, retaining the actual failure for the caller.
        if(menu->shown()) { const auto key=Fl::e_keysym; Fl::e_keysym=FL_Escape; menu->handle(FL_KEYDOWN); Fl::e_keysym=key; }
    }
};
}
// Test-owned catalog/windows only; no installed fonts or OS mouse injection.
int main() {
    try {
        Fl_Double_Window window(520,260);
        auto* chooser=new Fl_Font_Chooser(24,30,270,30);
        chooser->fonts({"Liberation Sans","Liberation Mono","Liberation Serif","Letter Gothic","Leelawadee UI"});
        chooser->value(0); int callbacks=0;
        chooser->callback([](Fl_Widget*,void* context) { ++*static_cast<int*>(context); },&callbacks);
        window.end(); window.show(); Fl::check();
        for(auto probe:{Probe{"Liberation Mono",""},Probe{"Letter Gothic","",true},Probe{"Liberation Serif","Liberation Serif"}}) {
            const auto before=callbacks;
            Fl::add_timeout(.02,Probe::click,&probe); chooser->popup(); Fl::remove_timeout(Probe::click,&probe);
            if(!probe.error.empty()) throw std::runtime_error(probe.error);
            if(!probe.invoked || !probe.accepted || callbacks!=before+1 || chooser->family()!=probe.family)
                throw std::runtime_error("Mouse did not commit "+probe.family+" exactly once; accepted="+std::to_string(probe.accepted));
        }
        window.hide(); std::cout<<"PASS actual popup mouse commits including preselected and filtered rows\n";
    } catch(const std::exception& error) { std::cerr<<error.what()<<'\n'; return 1; }
}
