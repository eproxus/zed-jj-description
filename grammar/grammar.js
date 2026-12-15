/**
 * Grammar for jj commit description files (`*.jjdescription`).
 *
 * The file is parsed line by line. Line tokens never contain the newline,
 * which is a separate token. The lexer only offers tokens that are valid in
 * the current parse state, so tokens with the same pattern do not conflict
 * unless they are valid at the same position. Lexical precedence decides
 * such cases, before match length.
 */

const SUBJECT_LIMIT = 50;

module.exports = grammar({
  name: 'jjdescription',

  extras: () => [],

  // Defined in src/scanner.c.
  externals: ($) => [
    $._comment_start,
    $.ignore_rest,
    $.path,
    $.file_count,
    $.insertion_count,
    $.deletion_count,
  ],

  rules: {
    // Each line ends with a newline or the end of the file. Nothing else may
    // follow the content of a line, so the tokens for a new line are never
    // valid in the middle of one.
    source_file: ($) =>
      seq(
        // Comments and blank lines before the subject.
        repeat(seq(optional($.comment), $._newline)),
        optional(
          choice(
            $.comment,
            $.ignored,
            seq(
              $.subject,
              repeat(seq($._newline, optional(choice($.body, $.comment)))),
              optional(seq($._newline, $.ignored)),
            ),
          ),
        ),
      ),

    // jj discards everything after a line that starts with "JJ: ignore-rest".
    // With a diff template, `jj describe` places the diff there.
    ignored: ($) =>
      seq(
        $.ignore_rest,
        optional(
          seq(
            $._newline,
            repeat(
              choice(
                $.diff,
                $.added_line,
                $.removed_line,
                seq($.comment, $._newline),
                $._newline,
              ),
            ),
            optional($.comment),
          ),
        ),
      ),

    // Lines that start with "JJ:" are removed by jj.
    comment: ($) =>
      seq(
        $._comment_start,
        optional(choice($.stat_row, $.stat_summary, $._comment_text)),
      ),

    _comment_text: () => token(prec(2, /[^\n]+/)),

    // A row of the diff stat, such as "    a.txt | 3 ++-".
    stat_row: ($) =>
      seq(
        $.path,
        /[ \t]*\|[ \t]*/,
        optional(
          choice(
            seq(
              $.count,
              optional(seq(/[ \t]+/, optional($.added), optional($.removed))),
            ),
            // Rows without a count, such as "(binary)".
            $._stat_text,
          ),
        ),
      ),

    count: () => token(prec(1, /[0-9]+/)),

    added: () => /\++/,

    removed: () => /-+/,

    _stat_text: () => /[^\n]+/,

    // The last line of the diff stat, such as
    // "4 files changed, 3 insertions(+), 1 deletion(-)".
    stat_summary: ($) =>
      seq(
        $.file_count,
        / files? changed/,
        optional(seq(',', $.insertion_count, / insertions?\(\+\)/)),
        optional(seq(',', $.deletion_count, / deletions?\(-\)/)),
      ),

    subject: ($) => seq($._subject_head, optional($.overflow)),

    _subject_head: () =>
      token(prec(1, new RegExp(`[^\\n]{1,${SUBJECT_LIMIT}}`))),

    // Valid only directly after a full subject head, so it always continues
    // the subject line.
    overflow: () => token(prec(4, /[^\n]+/)),

    body: ($) => $._text,

    // Includes the newline: the combined Diff injection contains only the
    // ranges of these nodes, so the newlines must be inside them.
    // Diff lines other than added and removed lines. These are injected
    // into the Diff language.
    diff: () => token(prec(1, /[^\n]+\n?/)),

    // Lines that start with "+" or "-", including the "+++" and "---" file
    // headers. These are not injected, because in Zed the innermost capture
    // replaces the whole style, which would hide a background color.
    added_line: () => token(prec(2, /\+[^\n]*\n?/)),

    removed_line: () => token(prec(2, /-[^\n]*\n?/)),

    _text: () => token(prec(1, /[^\n]+/)),

    _newline: () => '\n',
  },
});
