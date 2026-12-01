# Installed SDK discovery

The generated package finds FLTK 1.4.5 only if its target is absent, then imports
the exported static library and its public C++17/include/link requirements. Required
components are checked through standard CMake helpers. There is no source-tree
fallback, network, engine, font-binary or application dependency. An independent
consumer compiles the public header and runs the same native behavior contracts.
