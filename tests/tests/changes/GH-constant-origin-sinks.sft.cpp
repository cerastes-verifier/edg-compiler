//type:fp
//options:--c++20 --gnu_version=150000:--c++20 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] The origin of a constant: bounds, new and template arguments
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7201\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7202\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7203\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+7305\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+7305\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+7306\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+7306\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+7307\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+7307\n))
// 12/27/26  [GH #?]
//
// A literal that is the bound of an array, the count of a new-expression or a
// template argument records its origin; a computed value there records none.

int a1[7201];
int *p1 = new int[7202];
template<class T, T V> struct D {};
D<int, 7203> d1;
D<int, 7300 + 5> d2;
int *p2 = new int[7300 + 6];
int a3[7300 + 7];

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
