// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#pragma once
#include <FL/Fl_Group.H>
#include <functional>
#include <memory>
#include <string>
#include <vector>
class Fl_Input;

// goal: Choose one host-supplied font family using search and a preview dropdown.
// pre: GUI thread; FLTK parent owns the widget. Preview callbacks must not mutate
//      widgets/documents and must outlive any active popup invocation.
// result: One ordinary FLTK callback on a user commit; setters and cancellation
//         are silent. UTF-8 family names are owned, literal strings, not menu paths.
// internals: Native input/button and a bounded popup with visible-row rendering,
//            recent/all lists and keyboard navigation. No document engine or IO.
class Fl_Font_Chooser : public Fl_Group {
public:
    // Return true after drawing inside the supplied clipped row, false for native
    // fallback. The color is already contrasted against the selected/background row.
    using Preview = std::function<bool(const std::string&, int, int, int, int, Fl_Color)>;
    Fl_Font_Chooser(int x, int y, int width, int height, const char* label = nullptr);
    ~Fl_Font_Chooser() override;
    void fonts(std::vector<std::string> families);
    const std::vector<std::string>& fonts() const;
    int value() const; // Original catalog index; -1 is mixed/empty.
    void value(int index); // -1 or a valid index; invalid values throw unchanged.
    std::string family() const;
    Fl_Input& input(); // Borrowed, parent-owned; editable query, not authored state.
    void preview(Preview draw);
    void recent_fonts(std::vector<std::string> families); // Known unique names, max 6.
    const std::vector<std::string>& recent_fonts() const;
    // Optional shared session MRU; GUI-thread-only, no persistence. Hosts may
    // supply up to six unique names; unknown names are omitted by each catalog.
    void recent_history(std::shared_ptr<std::vector<std::string>> history);
    void captions(std::string recent, std::string all, std::string empty);
    void popup(bool filter_input = false); // Blocks like a native menu; Escape/outside cancel.
    bool popup_open() const;
    // Expanded dialogs may keep an ordinary editable field and full catalog list
    // visible. Same catalog indexes/callback contract; silent mode switch, GUI thread.
    void expanded(bool visible);
    bool expanded() const;
    std::vector<int> matches(const std::string& query) const; // Sorted UTF-8 substring matches; stable catalog indexes.
    bool commit_input(); // Exact known family only; one callback, even if unchanged.
    void cancel_input();
    void resize(int x, int y, int width, int height) override;
    int handle(int event) override;
protected:
    void draw() override;
private:
    struct Data;
    std::unique_ptr<Data> data_;
};
