//type:fp
//options:--c23 --gnu_version=150000:--c23 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] The origin of a constant: __generic records nothing
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+9101\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+9101\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+9121\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+9121\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+9131\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+9131\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+9141\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+9141\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+9151\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+9151\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+9161\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+9161\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+9001\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+0L\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+0L\n))
//match_regex:\A(?![\s\S]*cno_empty_initializer)
//match_regex:\A(?![\s\S]*cno_enumerator)
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 9111\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+9124\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+9201\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+9202\n)(?:[^\n]+\n)+
// 12/27/26  [GH #?]
//
// __generic leaves no node.  A constant operand that it picks has nothing
// recorded, whatever it is: a literal, an enumerator, an empty initializer or
// an aggregate, in an initializer, a list, an enumerator or a bound.

enum E { A = 9001, B = 9002, C = 9003 };
int i1 = __generic(1.0,,, 9101, 9102, 9103,,,);
enum E i2 = __generic(1.0,,, A, B, C,,,);
long i3 = __generic(1.0,,, (long){}, (long){}, (long){},,,);
struct P { int x; int y; } i4 = __generic(1.0,,, (struct P){9111, 9112}, (struct P){9113, 9114}, (struct P){9115, 9116},,,);
struct S { int x; int y; } i5 = { __generic(1.0,,, 9121, 9122, 9123,,,), 9124 };
enum F { Z1 = __generic(1.0,,, 9131, 9132, 9133,,,) };
int ab[__generic(1.0,,, 9141, 9142, 9143,,,)];
static int ac[__generic(1.0,,, 9151, 9152, 9153,,,)];
void f(int a[__generic(1.0,,, 9161, 9162, 9163,,,)]) {}
int k1 = 9201;
int k2[9202];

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
