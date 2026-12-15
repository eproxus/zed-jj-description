// External scanner for `JJ:` lines.
//
// Scanner tokens are tried before the internal lexer. This keeps the
// regular expressions for whole lines from shadowing a `JJ:` prefix.
//
// - COMMENT_START is `JJ:` at the start of a line.
// - IGNORE_REST is a whole line that starts with `JJ: ignore-rest`.
//
// The diff stat tokens depend on text later in the line. Regular
// expressions in tree-sitter have no lookahead, so the end of each token is
// set with `mark_end` while the scan continues past it:
//
// - STAT_PATH ends before the spaces that precede a `|` on the same line.
// - FILE_COUNT, INSERTION_COUNT and DELETION_COUNT end after the digits,
//   but only match if " file", " insertion" or " deletion" follows.

#include "tree_sitter/parser.h"

enum TokenType {
  COMMENT_START,
  IGNORE_REST,
  STAT_PATH,
  FILE_COUNT,
  INSERTION_COUNT,
  DELETION_COUNT,
};

void *tree_sitter_jjdescription_external_scanner_create(void) { return NULL; }

void tree_sitter_jjdescription_external_scanner_destroy(void *payload) {}

unsigned tree_sitter_jjdescription_external_scanner_serialize(void *payload,
                                                              char *buffer) {
  return 0;
}

void tree_sitter_jjdescription_external_scanner_deserialize(void *payload,
                                                            const char *buffer,
                                                            unsigned length) {}

static bool is_space(int32_t c) { return c == ' ' || c == '\t'; }

static bool is_digit(int32_t c) { return c >= '0' && c <= '9'; }

static bool is_line_end(TSLexer *lexer) {
  return lexer->lookahead == '\n' || lexer->eof(lexer);
}

static void skip_spaces(TSLexer *lexer) {
  while (is_space(lexer->lookahead)) {
    lexer->advance(lexer, true);
  }
}

// Consumes the digits and marks the token end after them.
static bool scan_digits(TSLexer *lexer) {
  if (!is_digit(lexer->lookahead)) {
    return false;
  }
  while (is_digit(lexer->lookahead)) {
    lexer->advance(lexer, false);
  }
  lexer->mark_end(lexer);
  return true;
}

// Consumes `word` as long as it matches. Returns the number of matched
// characters.
static unsigned scan_prefix(TSLexer *lexer, const char *word) {
  unsigned n = 0;
  while (word[n] && lexer->lookahead == word[n]) {
    lexer->advance(lexer, false);
    n++;
  }
  return n;
}

static bool scan_word(TSLexer *lexer, const char *word) {
  return word[scan_prefix(lexer, word)] == '\0';
}

// Scans the rest of a path up to a `|`. The token end is marked after the
// last character that is not a space.
static bool scan_path(TSLexer *lexer, bool has_text) {
  while (!is_line_end(lexer) && lexer->lookahead != '|') {
    bool space = is_space(lexer->lookahead);
    lexer->advance(lexer, false);
    if (!space) {
      lexer->mark_end(lexer);
      has_text = true;
    }
  }
  return has_text && lexer->lookahead == '|';
}

static bool scan_line_start(TSLexer *lexer, bool ignore_rest) {
  if (!scan_word(lexer, "JJ:")) {
    return false;
  }
  lexer->mark_end(lexer);
  lexer->result_symbol = COMMENT_START;
  if (ignore_rest && scan_word(lexer, " ignore-rest")) {
    while (!is_line_end(lexer)) {
      lexer->advance(lexer, false);
    }
    lexer->mark_end(lexer);
    lexer->result_symbol = IGNORE_REST;
  }
  return true;
}

bool tree_sitter_jjdescription_external_scanner_scan(
    void *payload, TSLexer *lexer, const bool *valid_symbols) {
  // All symbols are valid only during error recovery.
  if (valid_symbols[COMMENT_START] && valid_symbols[INSERTION_COUNT]) {
    return false;
  }

  if (valid_symbols[COMMENT_START] && lexer->get_column(lexer) == 0 &&
      lexer->lookahead == 'J') {
    return scan_line_start(lexer, valid_symbols[IGNORE_REST]);
  }

  bool path = valid_symbols[STAT_PATH];
  bool files = valid_symbols[FILE_COUNT];
  bool insertions = valid_symbols[INSERTION_COUNT];
  bool deletions = valid_symbols[DELETION_COUNT];

  if (insertions || deletions) {
    skip_spaces(lexer);
    if (!scan_digits(lexer) || lexer->lookahead != ' ') {
      return false;
    }
    lexer->advance(lexer, false);
    if (insertions && lexer->lookahead == 'i') {
      lexer->result_symbol = INSERTION_COUNT;
      return scan_word(lexer, "insertion");
    }
    if (deletions && lexer->lookahead == 'd') {
      lexer->result_symbol = DELETION_COUNT;
      return scan_word(lexer, "deletion");
    }
    return false;
  }

  if (!path && !files) {
    return false;
  }

  skip_spaces(lexer);

  // A line that starts with digits is a summary only if " file" follows.
  // Otherwise the scanned text is the start of a path.
  if (files && scan_digits(lexer)) {
    unsigned matched = scan_prefix(lexer, " file");
    if (matched == 5) {
      lexer->result_symbol = FILE_COUNT;
      return true;
    }
    // A partial match past the space ends in a character of the path.
    if (matched > 1) {
      lexer->mark_end(lexer);
    }
    lexer->result_symbol = STAT_PATH;
    return path && scan_path(lexer, true);
  }

  lexer->result_symbol = STAT_PATH;
  return path && scan_path(lexer, false);
}
