//type:fp
//options:--c23 --gnu_version=150000:--c23 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] A literal keeps its origin beside a _Static_assert message or an attribute string of the same text (C)
//require:DO_IL_LOWERING 1
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:\s+cno_literal\n(?:[^\n]+\n)*?value:\s+"message_first"
//match_regex:^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:\s+cno_literal\n(?:[^\n]+\n)*?value:\s+"literal_first"
//match_regex:^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:\s+cno_literal\n(?:[^\n]+\n)*?value:\s+"deprecated_first"
//match_regex:^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:\s+cno_literal\n(?:[^\n]+\n)*?value:\s+"literal_before_error"
//match_regex:^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:\s+cno_literal\n(?:[^\n]+\n)*?value:\s+"section_first"
//match_regex:^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:\s+cno_literal\n(?:[^\n]+\n)*?value:\s+"literal_before_alias"
// 12/27/26  [GH #?]
//
// See GH-constant-origin-string-pool.

_Static_assert(1, "message_first");
const char *f1(void) { return "message_first"; }

const char *f2(void) { return "literal_first"; }
_Static_assert(1, "literal_first");

__attribute__((deprecated("deprecated_first"))) void d1(void);
const char *f3(void) { return "deprecated_first"; }
const char *f4(void) { return "literal_before_error"; }
__attribute__((error("literal_before_error"))) void d2(void);
__attribute__((section("section_first"))) int s1;
const char *f5(void) { return "section_first"; }
const char *f6(void) { return "literal_before_alias"; }
void literal_before_alias(void) {}
__attribute__((alias("literal_before_alias"))) void d3(void);

/* @filter
file-scope constant
  source_corresp/name, type, orig_type, expr, origin, kind, value
func-scope constant
  source_corresp/name, type, orig_type, expr, origin, kind, value
 */
