/**
 * Grammar for jj commit description files (`*.jjdescription`).
 *
 * The file is parsed line by line. Each line token includes its newline,
 * so the last line does not need a trailing newline.
 */

const TEXT_LINE = /[^\n]+\n?/;

module.exports = grammar({
  name: 'jjdescription',

  extras: () => [],

  rules: {
    source_file: ($) =>
      seq(
        repeat(choice($.comment, $._blank)),
        optional(seq($.subject, repeat(choice($.body, $.comment, $._blank)))),
        optional($.ignored),
      ),

    // jj discards everything after a line that starts with "JJ: ignore-rest".
    // With a diff template, `jj describe` places the diff there.
    ignored: ($) =>
      seq($.ignore_rest, repeat(choice($.diff, $.comment, $._blank))),

    ignore_rest: () => token(prec(3, /JJ: ignore-rest[^\n]*\n?/)),

    diff: ($) => $._text,

    // Lines that start with "JJ:" are removed by jj.
    comment: () => token(prec(2, /JJ:[^\n]*\n?/)),

    subject: ($) => $._text,

    body: ($) => $._text,

    _text: () => token(prec(1, TEXT_LINE)),

    _blank: () => '\n',
  },
});
