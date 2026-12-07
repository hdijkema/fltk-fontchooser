# Font chooser API and ownership

Include fltk_fontchooser/font_chooser.h; link fltk-fontchooser::fltk-fontchooser.
All methods, row callbacks and shared-history operations are GUI-thread-only. A
FLTK parent owns the heap widget and its input/button. Data owns family names and
the preview function; the active popup owns its native lists/input. No persistence
or document mutation occurs in this component.

fonts accepts owned, nonempty, unique UTF-8 names and resets selection silently;
invalid input throws unchanged, and catalog replacement during a popup is rejected.
value uses the original catalog index, with -1 for mixed/empty. Invalid indexes
throw unchanged. family returns the committed owned name; input borrows the child
field, whose editable query is not committed state. matches returns original
indexes in case-folded alphabetic order, matching a Unicode substring. It is not a
locale-specific collation or fuzzy search contract.

commit_input accepts an exact available case-insensitive name, remembers it and
emits one ordinary callback, even when reselecting it. Unknown text returns false
without an authored choice. cancel_input restores the displayed committed name.
Programmatic setters, filtering and menu cancellation emit no callback. A host
must still validate its own command/revision/resources before authoring a document.

popup behaves like a native synchronous menu. Search/navigation are candidates;
click/Enter commits one original index. Escape/outside click cancel. It is bounded
by the screen work area and up to 500 logical pixels high, with native scrollbars.
Small result sets shrink. Down/F4 use a changed field as a filter, otherwise show
all families. The popup restores live prior focus/grab, closes on owner hide/
deactivation/destruction and uses a widget tracker during the nested event loop.
Exceptions from that loop restore popup state before propagating.

preview accepts a callback returning true after drawing inside its supplied clipped
rectangle, false to use native fallback. It receives the contrasted ink color.
Only visible rows render. Do not retain coordinates, mutate documents/widgets or
perform modal actions during painting. Exceptions fall back to native name drawing.
The host owns any borrowed callback resources until every active invocation ends.
Images, font engines and caches remain the host's responsibility.

recent_fonts restores known unique names (at most six) and returns a borrowed
const list. recent_history attaches a nonnull shared vector for hosts with multiple
pickers/windows. Hosts supply at most six unique names and mutate it on the GUI
thread only; rows unknown to an individual catalog are omitted. Commit updates the
shared MRU but leaves other widgets' committed selections independent. The host
can persist/restore this UI preference explicitly; the component never does so.
captions owns translated Recent/All/No-matches strings. Native colors come from the
input/current palette and inherited selection_color, without a theme dependency.

The arrow uses FLTK's native choice drawing and active scheme. Popup background,
input box/font/size and cursor ink follow the owning widget/input. Lists use the
arrow cursor; only editable input uses an insertion cursor. A theme-derived hover
accent is separate from selection and emits no callback or MRU change. Only the
previous/new hovered rows are invalidated. Row painters receive contrasted ink for
normal, hovered and selected rows. Public APIs remain unchanged in version 0.1.1.

Version 0.1.2 uses one native outer frame and the same inset/20-pixel choice arrow
as Fl_Input_Choice. The arrow shares input fill/ink and opens on left press; release
cannot reopen it. The popup search retains an ordinary outer field frame. Existing
native keyboard, preview, callback and cancellation contracts remain authoritative.

Version 0.1.3 makes anchored palettes/search popups temporary modal menus.
They remain above the active dialog and restore its modality/focus/grab on
close. Browsing and cancellation still do not publish a selection.

## Expanded presentation, SDK 0.2

expanded(true) silently displays the same editable input above a native full-list
browser, hiding the arrow. Give the control more than 24 logical pixels height.
expanded(false) restores compact presentation without committing. Switching during
an active popup throws unchanged. Indexes remain original catalog indexes; typed
known-name/list commits update the same selection/MRU and call the host once. Down/
F4 focuses the expanded list. Setters stay silent and literal names remain owned.
Expanded rows use the ordinary UI face; custom font previews remain popup-only.

## Popup acceptance (0.2.1)

A native mouse release accepts a row even if it is already the pending current/filtered candidate. Acceptance emits the ordinary callback once. Hover, filtering, programmatic setters and cancellation remain silent. Keyboard and expanded-mode contracts are unchanged.
