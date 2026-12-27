//type:fp
//options:--c++20 --gnu_version=150000:--c++20 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] The origin of a constant: a copy of an operand is not a zero
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//require:BACKING_EXPR_FOR_NONTYPE_TEMPL_ARG 0
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z0\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_empty_initializer\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z1\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z2\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z2\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z3\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z3\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z4\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z4\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z5\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z5\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z6\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z6\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: long\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: long\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: char\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: char\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: float\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: float\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: unsigned int\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: unsigned int\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z11\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: Z11\n))
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?expr:))
// 12/27/26  [GH #?]
//
// M5 over an operand that is a zero of the front end's own, T{}.
template<auto N> struct A {};
enum class Z0 : int {};
enum class Z1 : int {};
enum class Z2 : int {};
enum class Z3 : int {};
enum class Z4 : int {};
enum class Z5 : int {};
enum class Z6 : int {};
enum class Z11 : int {};
A<Z0{}> control;                     // the field is shown
A<(Z1{})> f1;                        // parentheses keep it
A<Z2(Z2{})> f2;                      // a functional cast
A<static_cast<Z3>(Z3{})> f3;         // static_cast
A<true ? Z4{} : Z4{}> f4;            // the conditional operator
A<(0, Z5{})> f5;                     // the comma operator
A<__extension__ Z6{}> f6;            // __extension__
A<+long{}> f7;                       // unary plus
A<__real char{}> f8;                 // __real
A<__builtin_fabsf(float{})> f9;      // a builtin that returns an argument
constexpr bool COND = true;
A<COND ? unsigned{} : 1u> f10;       // and a named condition
template<int N> struct S {};
S<COND ? int{} : 1> f12;             // and a parameter of another template
void g() {
  constexpr Z11 k{};
  A<k> f11;                          // a named constant
}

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
