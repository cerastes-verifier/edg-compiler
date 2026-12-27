//type:fp
//options:--c++20 --gnu_version=150000:--c++20 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] A string that a literal and a computed value share has no origin
//require:DO_IL_LOWERING 1
//cases:2
//match_regex:value:\s+"literal_first"
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:[^\n]*\n(?:[^\n]+\n)*?value:\s+"literal_first")
//match_regex:value:\s+"computed_first"
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:[^\n]*\n(?:[^\n]+\n)*?value:\s+"computed_first")
//match_regex:^(?:file|func)-scope constant#\d+\n(?:[^\n]+\n)*?origin:\s+cno_literal\n(?:[^\n]+\n)*?value:\s+"two_literals"
// 12/27/26  [GH #?]
//
// Identical strings are one object of the program whatever wrote them: the
// value of __builtin_FUNCTION() and a literal of the same bytes are still one
// constant (the static_asserts compare their addresses), in whichever order
// they are made, and it says nothing of what was written.  Two literals of the
// same bytes keep their origin.

// The literal first, then the computed string.
constexpr const char *p = "literal_first";
constexpr const char *literal_first() { return __builtin_FUNCTION(); }
static_assert(literal_first() == p, "one constant");

// The computed string first, then the literal.
constexpr const char *computed_first() { return __builtin_FUNCTION(); }
constexpr const char *c = computed_first();
constexpr const char *q = "computed_first";
static_assert(c == q, "one constant");

const char *r = "two_literals";
const char *s = "two_literals";

/* @filter
file-scope constant
  source_corresp/name, type, orig_type, expr, origin, kind, value
func-scope constant
  source_corresp/name, type, orig_type, expr, origin, kind, value
 */
