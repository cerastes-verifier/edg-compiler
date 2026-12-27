//type:fp
//options:--c23 --gnu_version=150000:--c23 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] The origin of a constant: the bounds of C
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7401\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7402\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7403\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7404\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+7308\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+7308\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+7309\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+7309\n))
// 12/27/26  [GH #?]
//
// A literal bound records its origin in C too, where the bound is scanned as
// an expression that need not be constant; a computed bound records none.

int c1[7401];
static int c2[(7402)];
void f(int c3[7403]) {}
void g(void) { static int c4[7404]; }
int c5[7300 + 8];
int c6[7300 + 9];

/* @filter
file-scope constant
  source_corresp/name, type, orig_type, expr, is_compound_literal,
  is_named_constant_definition, origin, kind, integer_value, float_value, value,
  first_constant, last_constant
func-scope constant
  source_corresp/name, type, orig_type, expr, is_compound_literal,
  is_named_constant_definition, origin, kind, integer_value, float_value, value,
  first_constant, last_constant
 */
