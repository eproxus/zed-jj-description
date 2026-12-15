; Captures with a specific suffix, such as @number.stat, get the color of
; their prefix by default. Each can be recolored through `theme_overrides`
; in the Zed settings.
(subject) @title

; Characters after the 50th in the subject.
(overflow) @string.special.overflow

(comment) @comment

(ignore_rest) @keyword

; Diff stat in comments, such as "a.txt | 3 ++-".
(path) @string.special.path

(count) @number.stat

(added) @diff.plus.stat

(removed) @diff.minus.stat

; Diff stat summary, such as "4 files changed, 3 insertions(+), 1 deletion(-)".
(file_count) @number.stat

(insertion_count) @diff.plus.stat

(deletion_count) @diff.minus.stat

; Diff lines after "JJ: ignore-rest". A background color can be set for
; these through `theme_overrides`.
(added_line) @diff.plus.line

(removed_line) @diff.minus.line
