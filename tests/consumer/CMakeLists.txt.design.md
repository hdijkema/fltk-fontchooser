# Independent installed consumer

Resolve the installed fltk-fontchooser 0.1 package and FLTK, then compile the public
native contracts without including the source library target. This checks exported
headers, C++ standard, namespace and static link requirements with actual runtime
search/commit/cancel/teardown behavior. Capture support uses fltk::images explicitly.
The test needs a desktop, has a deadline and touches no user/application data.

Require 0.1.1 so the independent installed contract exercises the corrected
choice glyph, pointer and light/dark hover behavior rather than an older archive.
