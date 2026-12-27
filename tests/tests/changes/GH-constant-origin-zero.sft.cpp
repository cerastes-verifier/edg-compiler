//type:fp
//options:--c++20 --gnu_version=150000:--c++20 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] The origin of a constant: a zero of the front end's own
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//require:BACKING_EXPR_FOR_NONTYPE_TEMPL_ARG 0
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z03\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z04\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z01\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z02\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int \*\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: short\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: O07\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z08\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1108\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: O08\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: char\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: char\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1109\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: O09\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?integer_value:\s+0\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?value:\s+\"[^\"\n]*Test_name\.c\"\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?value:\s+\"[^\"\n]*Test_name\.c\"\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?integer_value:\s+0LL\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: long long\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+0LL\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: long long\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+0UL\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: unsigned long\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?integer_value:\s+0UL\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: unsigned long\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+2077\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2077\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2078\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+2078\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?expr:))
// 12/27/26  [GH #?]
//
// The value of an initialization that writes no value holds "a zero of the
// front end's own" (Table O); a zero that was written is a literal.
template<auto N> struct A {};
enum class Z01 : int {};
enum class Z02 : int {};
enum class Z03 : int {};
enum class Z04 : int {};
enum class Z08 : int {};
A<Z03{}> z3;             // T{}: a braced functional cast with no operand
A<(Z04{})> z4;           // parentheses keep it
void f() {
  Z01 a{};               // {} of a scalar
  Z02 b = {};
  int *p{};              // the zero is converted
  short s = {};
}
struct O07 { int m; int n; };
void g() {
  O07 p = {};            // an aggregate without members
}
struct O08 { Z08 a; int b; };
struct O09 { char a = 1 - 1; int b; };
void h() {
  O08 o = {.b = 1108};   // a member left out before one with an initializer
  O09 q = {.b = 1109};   // a member's own initializer, folded to 0: not the front end's zero
}
int main() {}            // the return that is added to main
// Table O: the string of __builtin_FILE is the interpreter's
constexpr const char *file = __builtin_FILE();
// Record 0084, M5: a zero and a computed zero of one value are two
// constants: neither lends its field to the other (in both orders).
template<auto N> struct B {};
using LL = long long;
A<LL{}> first;           // the front end's zero
B<+LL{}> second;         // a computed one
using UL = unsigned long;
B<+UL{}> third;          // the other order
A<UL{}> fourth;
// the same with a literal
A<2077> a2077;
B<+2077> b2077;
B<+2078> b2078;          // the other order
A<2078> a2078;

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
