//type:fp
//options:--c++20 --gnu_version=150000:--c++20 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] The origin of a constant: an enumerator as named
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//require:BACKING_EXPR_FOR_NONTYPE_TEMPL_ARG 0
//cases:2
//match_regex:^func-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_enumerator\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E01\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E01\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E01\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^func-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_enumerator\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E02\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^func-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_enumerator\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E03\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^func-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_enumerator\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E04\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_enumerator\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E05\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_enumerator\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E06\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_enumerator\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E07\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_enumerator\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: S08::E08\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+3011\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+3011\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+3012\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+3012\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E13\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E13\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E14\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E14\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E15\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E15\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E16\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E16\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+3018\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+3018\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E21\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E21\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+3032\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+3032\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+3033L\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+3033L\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+3019L\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+3019L\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_enumerator\n)(?=(?:[^\n]+\n)*?integer_value:\s+3021\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E19\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^file-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+3021\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E19\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^func-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_enumerator\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E24\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E24\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E24\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+3026\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+3026\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+3025\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+3025\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_enumerator\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: E20\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?expr:))
// 12/27/26  [GH #?]
//
// M1: the copy that a use of an enumerator's name makes, with nothing
// applied but parentheses, holds "an enumerator as named".  A definition
// never does.  The definitions here are computed, so none holds a literal.
template<auto N> struct A {};
enum E01 { V01 = 1500 + 1501 };
enum E02 { V02 = 1500 + 1502 };
enum E03 { V03 = 1500 + 1503 };
enum E04 { V04 = 1500 + 1504 };
enum E05 { V05 = 1500 + 1505 };
enum E06 { V06 = 1500 + 1506 };
enum class E07 { V07 = 1500 + 1507 };
struct S08 { enum E08 { V08 = 1500 + 1508 }; };
void uses() {
  E01 v01 = V01;          // a whole initializer
  E02 a02[1] = {V02};     // an element
  E03 v03 = V03;
  switch (v03) { case V03: break; } // a case label
  E04 v04 = (V04);        // parentheses
}
A<V05> a05;               // a template argument
A<(V06)> a06;
A<E07::V07> a07;          // qualified
A<S08::V08> a08;          // a member enumeration
// M5: every other form holds no value of the field.
enum E11 { V11 = 1500 + 1511 };
enum E12 { V12 = 1500 + 1512 };
enum E13 { V13 = 1500 + 1513 };
enum E14 { V14 = 1500 + 1514 };
enum E15 { V15 = 1500 + 1515, W15 = 1500 + 1516 };
enum E16 { V16 = 1500 + 1517 };
enum E17 { V17 = 1500 + 1518 };
enum E18 { V18 = 1500 + 1519 };
A<+V11> a11;              // unary plus
A<(int)V12> a12;          // a cast
A<(E13)V13> a13;          // to the same type
A<static_cast<E14>(V14)> a14;
A<true ? V15 : W15> a15;  // the conditional operator
A<(0, V16)> a16;          // the comma operator
A<V17 + 0> a17;           // a computed value
enum E21 { V21 = 1500 + 1531 };
enum E22 { V22 = 1500 + 1532 };
enum E23 { V23 = 1500 + 1533 };
A<__extension__ V21> a21;  // __extension__
A<__real V22> a22;         // __real
A<__builtin_expect(V23, 0)> a23; // a builtin that returns an argument
template<long N> struct Lg {};
Lg<V18> a18;              // converted: no literal is carried
// M5: the value of a template parameter, and of a named constant
enum E19 { V19 = 1500 + 1521 };
template<E19 N> struct T { A<N> inner; };
T<V19> t19;               // T's own argument is the name as written
enum E24 { V24 = 1500 + 1524 };
void named() {
  constexpr E24 k = V24;  // the constant of the definition of k
  A<k> a24;               // the value of a named constant
}
// an enumerator made by increment
enum E20 { A20 = 1500 + 1525, B20 };
A<B20> a20;

/* @filter
file-scope constant
  type, orig_type, expr, nullptr_keyword, null_keyword,
  is_compound_literal, is_named_constant_definition, origin, kind, integer_value, float_value, value,
  first_constant, last_constant
func-scope constant
  type, orig_type, expr, nullptr_keyword, null_keyword,
  is_compound_literal, is_named_constant_definition, origin, kind, integer_value, float_value, value,
  first_constant, last_constant
 */
