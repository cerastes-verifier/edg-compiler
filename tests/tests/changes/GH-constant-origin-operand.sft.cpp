//type:fp
//options:--c++20 --gnu_version=150000:--c++20 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] The origin of a constant: a copy of an operand is not a literal
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//require:BACKING_EXPR_FOR_NONTYPE_TEMPL_ARG 0
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+2001\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2002\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2002\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2003\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2003\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2004\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2004\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2005\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2005\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2006\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2006\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2007L\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2007L\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2008\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2008\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2009\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2009\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2010\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2010\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2011\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2011\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+0LL\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: long long\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+0LL\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: long long\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2012\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2012\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2013L\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2013L\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2014\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2014\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?float_value:\s+\(2015\.0\)\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?float_value:\s+\(2015\.0\)\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?float_value:\s+\(2016\.0\)\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?float_value:\s+\(2016\.0\)\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2030\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2030\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2050\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2050\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2034UL\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2034UL\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2035\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2035\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2040\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2040\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2041\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2041\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+98\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: char\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+98\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: char\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2043\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2043\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2044\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2044\n))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+2045\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+2045\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+1046L\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^file-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+1046L\n)(?!(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?expr:))
// 12/27/26  [GH #?]
//
// M5: each grammar form whose result can be an operand's own constant has
// none, here where no backing expression is recorded.
template<auto N> struct A {};
A<2001> control;                  // a literal: the field is shown
A<+2002> f01;                     // unary plus
A<(int)2003> f02;                 // a cast, to the same type too
A<static_cast<int>(2004)> f03;    // static_cast
A<int(2005)> f04;                 // a functional cast
A<int{2006}> f05;                 // a braced functional cast with an operand
A<(long)2007> f06;                // a cast that converts
A<true ? 2008 : 0> f07;           // the conditional operator
A<false ? 0 : 2009> f08;
A<(0, 2010)> f09;                 // the comma operator
A<__real 2011> f10;               // __real
A<__imag 2017LL> f27;             // __imag
A<__extension__ 2012> f11;        // __extension__
A<__builtin_expect(2013L, 0L)> f12; // a builtin that returns an argument
A<__builtin_abs(2014)> f13;
A<__builtin_fabs(2015.0)> f14;
A<__builtin_ceil(2016.0)> f15;
#define ONE2030 2030
#define TWO2031 2031
#define DIFF2032 2032
// A choice inside one macro's text.  The condition is computed here, and such
// a choice holds none even without M5's clears.
#define CHOOSE (ONE2030 == DIFF2032 ? TWO2031 : ONE2030)
A<CHOOSE> f16;
// M9: the range guard compares the coordinates of the start and of the end that
// the configuration records.  With FULLY_RESOLVED_MACRO_POSITIONS it tells the
// parts of one macro's text apart (f19); without it, nothing inside one macro
// invocation, and then these cases rest on M5 alone.
#define F (1 ? 2 : 3)
A<F> f19;
// M5 alone in every configuration: the first and the last token come from one
// place of one macro's text, and the condition is a literal.  Without M5's
// clears this one holds "a literal".
#define L2050 2050
#define LIMIT (L2050 ? L2050 : L2050)
A<LIMIT> f28;
A<sizeof(char[2034])> f17;        // a fold: not vouched for
constexpr int cf() { return 2035; }
A<cf()> f18;                      // a constexpr function's result
// M5: the value of a named constant, of an element, of a member
struct M { int m; };
struct S { enum { E = 1000 + 1045 }; static constexpr long s = 1046; };
void reads() {
  constexpr int n = 2040;
  A<n> f20;                       // a named constant
  constexpr int arr[] = {2041};
  A<arr[0]> f21;                  // an element
  constexpr char str[] = "abc";
  A<str[1]> f22;                  // a character of a string
  constexpr M mm{2043};
  A<mm.m> f23;                    // a member
  constexpr int arr2[] = {2044};
  A<*arr2> f24;                   // *p
  constexpr S st{};
  A<st.E> f25;                    // a member selection of an enumerator
  A<st.s> f26;                    // and of a static member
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
