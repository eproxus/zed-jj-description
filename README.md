# Jujutsu (jj) Description for Zed

Syntax highlighting for Jujutsu (jj) commit description files in Zed.
jj names these files `editor-*.jjdescription`.

Highlighted elements:

- The subject (first line of the message). Characters after the 50th are
  marked.
- `JJ:` comment lines.
- The diff stat in comments: paths, counts, and the `+` and `-` bars.
- The `JJ: ignore-rest` marker.
- The diff after `JJ: ignore-rest`, highlighted by Zed's Diff language.

Long lines wrap at the editor width.

## Settings

An extension cannot set the line length or wrap guides. To show guides at
the subject and body limits, add this to the Zed settings:

```json
{
  "languages": {
    "Jujutsu (jj) Description": {
      "preferred_line_length": 72,
      "wrap_guides": [50, 72]
    }
  }
}
```

## Colors

Each capture gets the color of its prefix by default. For example,
`number.stat` gets the color of `number`. Each one can be recolored with
`theme_overrides` in the Zed settings.

| Capture                   | Element                                |
| ------------------------- | -------------------------------------- |
| `title`                   | Subject                                |
| `string.special.overflow` | Subject characters after the 50th      |
| `comment`                 | `JJ:` lines                            |
| `keyword`                 | `JJ: ignore-rest`                      |
| `string.special.path`     | Path in a diff stat row                |
| `number.stat`             | Line count and number of changed files |
| `diff.plus.stat`          | `+` bars and number of insertions      |
| `diff.minus.stat`         | `-` bars and number of deletions       |
| `diff.plus.line`          | Added line in the diff                 |
| `diff.minus.line`         | Removed line in the diff               |

Example with a background for added and removed lines:

```json
{
  "theme_overrides": {
    "One Dark": {
      "syntax": {
        "string.special.overflow": { "color": "#e5c07bff" },
        "diff.plus.line": { "background_color": "#2b3a2bff" },
        "diff.minus.line": { "background_color": "#3f2b2dff" }
      }
    }
  }
}
```

Replace `One Dark` with the name of the active theme. For the colors of
the Zed diff view, use the `created.background` and `deleted.background`
values of that theme. The background covers the text of the line, not
the full editor width.

### Subject length

The subject limit of 50 characters is fixed. Zed language extensions
cannot read settings, so the limit is part of the compiled grammar.

To turn off the warning, give `string.special.overflow` the style of
`title` in the active theme. Example for One Dark:

```json
{
  "theme_overrides": {
    "One Dark": {
      "syntax": {
        "string.special.overflow": { "color": "#d07277ff" }
      }
    }
  }
}
```

If the theme sets a `font_weight` or `font_style` for `title`, add the
same values.

## Install as a dev extension

1. In Zed, run `zed: install dev extension`.
2. Select this directory.

The grammar is loaded from the repository in `extension.toml`
(`[grammars.jjdescription]`), at the commit in `rev`. After a grammar
change, commit it and set `rev` to the new commit.

## Development

The grammar is in `grammar/`. Its external scanner is in
`grammar/src/scanner.c`. The queries are in `languages/jjdescription/`.

Highlight tests need a tree-sitter configuration with a parser directory
that contains this grammar, for example a symlink named
`tree-sitter-jjdescription` that points to `grammar/`.

```sh
cd grammar
tree-sitter generate
tree-sitter test
```

## License

MIT. See [LICENSE](LICENSE).
