//type:fp
//options:--c++20 --gnu_version=150000:--c++20 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] The origin of a constant: braced lists that a form hands on
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//require:BACKING_EXPR_FOR_NONTYPE_TEMPL_ARG 0
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 2101\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 2101\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+2101\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+2102\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 2119\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 2119\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2119\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2119\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2120\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2120\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 2121\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+2121\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+2122\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 2123\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+2123\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+2124\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 2125\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+2125\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+2126\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 2127\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+2127\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+2128\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: B1\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: B1\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2103\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2103\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2104\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2104\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: B2\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: B2\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2105\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2105\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2106\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2106\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: B3\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: B3\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2107\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2107\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2108\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2108\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: B4\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: B4\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2109\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2109\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2110\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2110\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: B5\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: B5\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2111\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2111\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2112\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2112\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: B6\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: B6\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2113\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2113\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2114\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2114\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: (?:const )?B7\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: (?:const )?B7\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2115\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2115\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2116\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2116\n))
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?expr:))
// 12/27/26  [GH #?]
//
// M4 and M5 clear a container together with its members.
struct B0 { int m, n; };
struct B1 { int m, n; };
struct B2 { int m, n; };
struct B3 { int m, n; };
struct B4 { int m, n; };
struct B5 { int m, n; };
struct B6 { int m, n; };
struct B7 { int m, n; };
struct B9 { int m, n; };
// A list as a template argument fails closed here.  The range guard (M9) remembers
// no range for a list, so the aggregate holds none (its members keep theirs); the
// interpreter builds the class value of a temporary argument anew, so neither
// the aggregate nor its members holds any.
template<B0 N> struct C0 {};
C0<{2101, 2102}> c0;                // a braced list as the argument
template<auto N> struct C {};
C<B9{2119, 2120}> c9;               // a temporary of a written list as the argument
// The same lists as an ordinary initializer and as a run-time argument are
// the braced list that was written: the aggregate and its members hold one.
void use0(B0);
void use9(B9);
void lists() {
  B0 l0 = {2121, 2122};
  use0({2123, 2124});
  B9 l9 = B9{2125, 2126};
  use9(B9{2127, 2128});
}
C<true ? B1{2103, 2104} : B1{1, 2}> c1; // the conditional operator
C<(0, B2{2105, 2106})> c2;          // the comma operator
C<(B3)B3{2107, 2108}> c3;           // a cast
C<static_cast<B4>(B4{2109, 2110})> c4;
C<__extension__ B5{2111, 2112}> c5; // __extension__
struct E6 { B6 s; };
void reads() {
  constexpr E6 arr[] = {{{1, 2}}, {{2113, 2114}}};
  C<arr[sizeof(int) == 4].s> c6;    // a member of an element, arr[COND].s
  constexpr B7 k{2115, 2116};
  C<k> c7;                          // a named constant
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
