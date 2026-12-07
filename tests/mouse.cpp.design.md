# mouse.cpp: real popup mouse acceptance regression

A synthetic five-family catalog opens the actual chooser popup. A timer locates
the native browser row and dispatches FL_PUSH/FL_RELEASE with Fl::handle, rather
than directly calling its callback. Cases click another candidate, an already
keyboard-selected candidate and a sole filtered candidate. Each must commit the
expected stable index once. A safety Escape cancels a failure to avoid a hang.

The original FL_WHEN_RELEASE implementation fails the preselected-row case;
FL_WHEN_RELEASE_ALWAYS passes all cases. The fixture owns its window/timers and
uses no preferences, document, system clipboard or files. It requires a desktop
and runs serially with the other component GUI tests.
