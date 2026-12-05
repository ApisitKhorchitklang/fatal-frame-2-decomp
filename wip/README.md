# Drafts that do not match yet

These C files are close but do not compile to the original bytes yet, so the
build does not use them. Each one has a small difference left (register choice,
block order or store order). Move a file to `src/game/` once
`tools/dev/check.sh game/<name>` reports a match and the full build passes.
