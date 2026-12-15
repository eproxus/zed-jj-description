# Jujutsu (jj) Description for Zed

Syntax highlighting for Jujutsu (`jj`) commit description files in Zed
(named `editor-*.jjdescription`).

![A jj commit description with a diff, highlighted in Zed](docs/screenshot.png)

Highlighted elements:

- The subject line is emphasized and any part longer than 50 characters is
  highlighted.
- `JJ:` lines are shown as comments and markers are highlighted.
- The various diff components:
  - Stats such as paths, counts, and the `+` and `-` bars are colored.
  - The diff itself is highlighted by Zed's Diff syntax.

Long lines wrap at the editor width by default.

## Settings

Zed extensions cannot set the line length or wrap guides, so this needs to be
done by the user. To show guides at the subject and body limits, add this to
your Zed settings (`settings.json`):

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

The following Zed captures are used:

| Zed Capture Name          | Jujutsu Element                        |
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

In Zed, captures are colored by their prefix. For example, `number.stat` gets
the color of `number` if no more specific override exists. Groups can then be
further recolored with `theme_overrides` in the Zed settings.

Example with a background for added and removed lines based on the One Dark
theme:

```json
{
  "theme_overrides": {
    "One Dark": {
      "syntax": {
        "diff.plus.line": { "background_color": "#2b3a2bff" },
        "diff.minus.line": { "background_color": "#3f2b2dff" }
      }
    }
  }
}
```

Replace `One Dark` with the name of the active theme, and base colors on that
theme for greater consistency. To get the same colors as the Zed diff view, use
the `created.background` and `deleted.background` values of that theme.

### Subject length

The subject limit of 50 characters is fixed. The limit is part of the
tree-sitter grammar, which is compiled and cannot be parameterized in Zed.

To disable the warning highlight, give `string.special.overflow` the same style
as `title` in the active theme. Example for One Dark:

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

If the theme sets a `font_weight` or `font_style` for `title`, add those same
values too.

## Install as a dev extension

1. In Zed, run `zed: install dev extension`.
2. Select this directory.

The grammar is loaded from the repository specified in `extension.toml` (under
`[grammars.jjdescription]`), at the commit specified in `rev`. A grammar change
needs to be committed separately first, and then `rev` needs to be set to the
new commit for it to take effect.

The repository is set to GitHub, so a grammar commit only builds after it is
pushed. To try a grammar change before pushing, set `repository` to the local
checkout, for example `file:///path/to/zed-jj-description`. Do not commit this
change.

## Development

The tools are managed with [mise](https://mise.jdx.dev). To install them and
run all tests and linters:

```sh
mise install
mise run ci
```

The generated parser files in `grammar/src` are checked in, because Zed
compiles them from the commit in `rev`. After a change to `grammar.js`, run
`mise run generate`. `mise run ci` fails if these files are out of date, or if
`rev` is not the last commit that changed the grammar.

`mise tasks` lists the individual tasks.

## License

MIT. See [LICENSE](LICENSE).
