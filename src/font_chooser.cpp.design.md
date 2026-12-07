# Native search, preview rows and popup lifetime

Data owns catalog names, committed index, preview function, captions and shared MRU;
its field/button pointers are borrowed from the parent-owned child list. Entry
handles closed-field Enter, Escape, Down/F4. Native input editing owns query text;
commit_input resolves an exact case-folded known name and updates the MRU before
calling the host. value/fonts setters are silent, checked before publication.

folded uses FLTK Unicode decode/case/encode independent of process locale. matches
returns matching original indexes sorted by folded name. Names bypass menu-path/
shortcut syntax. Native row drawing disables @symbol interpretation. native_face
registers native font metadata once and maps regular FLTK face names; no matching
face uses ordinary UI text. Hosts can replace only preview drawing, not input or
selection semantics.

Popup owns one search field, recent/all captions, two native Hold_Browser lists
and a no-matches label. List overrides row height/width/drawing while reusing native
scrollbars/selection. It invokes the painter only for visible clipped rows and
contrasts against the actual selected background. Recent rows map back to original
catalog indexes. Searching hides the recent section and rebuilds candidates, not
committed state. Enter/click accepts one index; Up/Down/Page keys change candidates,
Escape/outside cancels. No hover operation invokes the document callback.

The stack popup restores prior Fl_Group construction state and tracks chooser,
focus and previous grab lifetimes. Restoration closes the window, releases/restores
native grab, clears active state and restores surviving focus before host actions.
Exceptions during the nested loop restore state then propagate; owner teardown
closes the active stack window without giving it ownership of the chooser. The
popup fits work-area geometry, caps height at 500 and shrinks for small result sets.
Closing actions hide immediately. The nested wait is bounded to 50 ms because a
timer/host callback can set completion without producing another native input
message; an unbounded wait caused intermittent hangs in cold standalone tests.
The focused cancellation/commit/teardown contract passes five consecutive runs
after this correction, without mouse/key activity from the user.
Native clipping and scrollbars handle large catalogs. Palette/captions come from
the host; no CSS, engine, database, network or font-installation dependency exists.

Native contracts and the installed consumer exercise cancellation, one callback,
UTF-8/literal matching, shared MRU versus independent selection, outside click,
bounded visible-row drawing, light/dark and deletion during a nested popup.
Physical IME/accessibility/non-Windows behavior remains unqualified.

## Native arrows, hover and palette (0.1.1)

Arrow retains Fl_Button handling/box and uses fl_draw_arrow with FL_ARROW_CHOICE,
so the glyph follows the active FLTK scheme independently of label-symbol support.
Popup copies the owner's background and input box/font/size/cursor properties;
section headings derive their face/size from that input. There is no CSS dependency.

List tracks a hovered row separately from its native selected value. Popup resolves
root mouse coordinates after native dispatch/scrolling, uses an arrow over lists
and an insertion cursor only over the search field. Hover invalidates the previous
and next row through redraw_line; filtering clears hover before rebuilding rows.
Selected rows keep selection_color; other hovered rows mix selection/background.
Both native and host-preview ink contrast against the actual row background.
Leaving restores ordinary painting; hover never changes candidate/committed value,
MRU or callback count. Native Windows tests verify the actual cursor and row pixels
in both palettes, not just private state.

## Compound field alignment, 0.1.2

The chooser has one native outer frame, an inset flat input and a 20-pixel flat
arrow. resize uses the same native box insets as Fl_Input_Choice; draw shares the
input fill/ink with the arrow and uses the exact native choice-arrow rectangle.
The popup's search field takes its frame from the owner, not the flat inner input.
Arrow opens on left press like a native dropdown; release does not invoke it again.
All entry/search/commit/MRU/teardown paths remain the existing FLTK implementation.

draw follows Fl_Group's damage convention: repaint the outer frame only for full
damage, then draw damaged children. Editing the input cannot erase an undamaged
arrow. The arrow's fill/ink tracks the input and invalidates itself when changed.
Post-popup drag/release is consumed without a command-button value or second open.

## Modal dropdown ownership

The popup explicitly calls set_modal before show, matching FLTK 1.4.5's
own menu-window construction. Fl_Menu_Window alone does not set that flag. On
Windows it supplies transient ownership through FLTK's native driver, keeps the
popup above the active dialog and permits its editable/list controls to receive
focus. Hide restores the preceding modal through FLTK; scoped focus/grab cleanup
still runs on cancel, exceptions and anchor teardown. No global topmost flag,
platform-specific production code or new public API is introduced.

## Font tab and effect delivery (2026-12-01)

Data owns borrowed parent-owned native input/arrow/browser pointers and a sorted
row-to-catalog index map. Expanded mode hides the arrow, lays out the input over the
full catalog, and synchronizes programmatic value with the native list. List/known typed
commits share value/MRU/callback paths; Down/F4 focus the visible list. Compact popup
behavior is unchanged. The expanded list uses ordinary UI text rather than expensive
font previews.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.

## Mouse acceptance correction (0.2.1)

Popup List uses native FL_WHEN_RELEASE_ALWAYS rather than FL_WHEN_RELEASE.
The popup preselects a current/filtered candidate; a native hold browser otherwise
does not call back when that already-selected row is clicked. Keyboard navigation
followed by clicking and filtered single-result clicks therefore appeared random.
Release-always commits through the same acceptance path exactly once. Setters,
filtering, hover and cancellation remain silent. Native mouse tests dispatch real
FL_PUSH/FL_RELEASE through the popup, including unchanged preselected rows.
