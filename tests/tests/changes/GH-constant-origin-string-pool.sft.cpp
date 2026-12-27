//type:fp
//options:--c++20 --gnu_version=150000:--c++20 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] A literal keeps its origin beside a static_assert message or an attribute string of the same text
//require:DO_IL_LOWERING 1
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:\s+cno_literal\n(?:[^\n]+\n)*?value:\s+"message_first"
//match_regex:^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:\s+cno_literal\n(?:[^\n]+\n)*?value:\s+"literal_first"
//match_regex:^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:\s+cno_literal\n(?:[^\n]+\n)*?value:\s+"deprecated_first"
//match_regex:^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:\s+cno_literal\n(?:[^\n]+\n)*?value:\s+"lit_before_deprecated"
//match_regex:^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:\s+cno_literal\n(?:[^\n]+\n)*?value:\s+"section_first"
//match_regex:^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:\s+cno_literal\n(?:[^\n]+\n)*?value:\s+"lit_before_nodiscard"
// 12/27/26  [GH #?]
//
// The message of a static_assert and the string of an attribute are not strings
// of the program: a shared constant for them would take away the origin that a
// literal of the same bytes records, in whichever order they are read.

// The message first, then the literal.
static_assert(true, "message_first");
const char *m1 = "message_first";

// The literal first, then the message.
const char *m2 = "literal_first";
static_assert(true, "literal_first");

// The same for attribute strings.
[[deprecated("deprecated_first")]] void d1();
const char *a1 = "deprecated_first";
const char *a2 = "lit_before_deprecated";
[[deprecated("lit_before_deprecated")]] void d2();
__attribute__((section("section_first"))) int s1;
const char *a3 = "section_first";
const char *a4 = "lit_before_nodiscard";
[[nodiscard("lit_before_nodiscard")]] int d3();

/* @filter
file-scope constant
  source_corresp/name, type, orig_type, expr, origin, kind, value
func-scope constant
  source_corresp/name, type, orig_type, expr, origin, kind, value
 */
