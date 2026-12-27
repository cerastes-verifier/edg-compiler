//type:fp
//options:--c23 --gnu_version=150000:--c23 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] The origin of a constant beside a kept expression, in C
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7002\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7003\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7007\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7008\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7004\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7005\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7006\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7001\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7009\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?integer_value:\s+0\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: short\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+7010\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+7010\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7121\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7122\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+7123\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 7101\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 7101\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 7103\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 7103\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 7105\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 7105\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 7111\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 7113\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 7115\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+7012\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+7012\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+\"x7014\"\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+\"y7015\"\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?expr:))
// 12/27/26  [GH #?]
//
// C records a backing expression for every constant that is kept, so a
// result there has an expression and no field (M4); the literal below it
// keeps its own.  The forms of C that C++ lacks are here.
int q1 = __builtin_choose_expr(1, 7002, 0);
int q2 = _Generic(0, int: 7003);
int q3 = __extension__ 7007;
int q4 = (int)7008;
void f(void) {
  int q5 = ({ 7004; });
  int q6 = (0, 7005);
  int q7 = 1 ? 7006 : 0;
  int q8 = +7001;
  int q9 = (int){7009};     // an automatic compound literal keeps the value
  short q10 = {};           // the front end's zero
}
static int q11 = (int){7010}; // a static compound literal
// The parenthesis that an operator traps is the operand's own.
int p1 = sizeof((7121));
int p2 = _Alignof((7122));
int p3 = __alignof__((7123));
// A choice between two braced lists: neither aggregate of the choice holds the
// field in static storage, and in a function each written list keeps its own.
struct R { int a; int b; };
static struct R r1 = __builtin_choose_expr(1, (struct R){7101, 7102}, (struct R){7103, 7104});
static struct R r2 = _Generic(0, int: (struct R){7105, 7106}, default: (struct R){7107, 7108});
void g(void) {
  struct R r3 = __builtin_choose_expr(1, (struct R){7111, 7112}, (struct R){7113, 7114});
  struct R r4 = _Generic(0, int: (struct R){7115, 7116}, default: (struct R){7117, 7118});
}
// M1: every use of an enumerator is converted or recorded in C; the
// definition never holds the value "an enumerator as named".
enum EV { V7012 = 3500 + 3512 };
enum EV x12 = V7012;
char s14[] = "x7014";
char t15[5] = "y7015";      // the terminator is dropped in place

/* @filter
file-scope constant
  source_corresp/name, type, orig_type, expr, nullptr_keyword, null_keyword,
  is_compound_literal, is_named_constant_definition, origin, kind, integer_value, float_value, value,
  first_constant, last_constant
func-scope constant
  source_corresp/name, type, orig_type, expr, nullptr_keyword, null_keyword,
  is_compound_literal, is_named_constant_definition, origin, kind, integer_value, float_value, value,
  first_constant, last_constant
 */
