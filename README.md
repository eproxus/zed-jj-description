# Jujutsu (jj) Description for Zed

Syntax highlighting for Jujutsu (jj) commit description files in Zed.
jj names these files `editor-*.jjdescription`.

Highlighted elements:

- The subject (first line of the message).
- `JJ:` comment lines.
- The `JJ: ignore-rest` marker.
- The diff after `JJ: ignore-rest`, highlighted by Zed's Diff language.

## Install as a dev extension

1. In Zed, run `zed: install dev extension`.
2. Select this directory.

The grammar is loaded from the local repository at the commit in
`extension.toml` (`[grammars.jjdescription]`). After the grammar changes,
commit and update `rev`.

## Tests

The grammar is in `grammar/`. Its queries are in `languages/jjdescription/`.

```sh
cd grammar
tree-sitter generate
tree-sitter test
```
