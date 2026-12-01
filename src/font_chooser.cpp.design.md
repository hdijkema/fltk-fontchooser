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
