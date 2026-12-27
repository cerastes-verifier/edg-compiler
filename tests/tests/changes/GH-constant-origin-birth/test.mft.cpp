//type:fp
//options:--c++20 --gnu_version=150000:--c++20 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] The origin of a constant: a literal as written
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//require:BACKING_EXPR_FOR_NONTYPE_TEMPL_ARG 0
//source_files:pre.h
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1001\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1002\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1003\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1008\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1009\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1010\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1011\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1014\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+202002L\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1028U\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: char16_t\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: bool\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?float_value:\s+\(1\.5\)\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?nullptr_keyword:\s+TRUE\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?null_keyword:\s+TRUE\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1054\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1058\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1055\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1056\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1059\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1017L\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1018U\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1019UL\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1029\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+4294967295L\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+-1L\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"R1023\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"C1024\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"D1025\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"C1051\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"D1052\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"D1053\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"E1021\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"U1022\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"TAB\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"A1046\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"B1047\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"B1047\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"H1048\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"H1048\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"G1049\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"G1049\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 1039\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1039\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1040\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?kind:\s+ck_aggregate\n)(?=(?:[^\n]+\n)*?first_constant:\s+(?:file|func)-scope constant#\d+: 1041\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1041\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1030\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1031\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1032\n)(?=(?:[^\n]+\n)*?is_compound_literal:\s+TRUE\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+1033\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: int\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+1033L\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+1033L\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+\"str1035\"\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+\"abcd1036\"\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+\"x1037\"\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+\"1038\"\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+\"[^\"\n]*Test_name\.c\"\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?value:\s+\"dep1043\"\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?value:\s+\"dep1043\"\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?value:\s+\"fn1044\"\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?value:\s+\"fn1044\"\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+\"x1045\"\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?value:\s+\"fn1045\"\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?value:\s+\"fn1045\"\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?kind:\s+ck_ptr_to_member\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?kind:\s+ck_ptr_to_member\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+1050U?L?L?\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+1050U?L?L?\n))
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?expr:))
// 12/27/26  [GH #?]
//
// A constant that was written as one literal holds the value "a literal";
// every other one holds none (the display prints it only when it has one).
// Where no backing expression is recorded (a template argument outside a
// template) the field stands alone.
#include "pre.h"
template<auto N> struct A {};
template<long N> struct Lg {};
template<unsigned N> struct U {};
template<decltype(sizeof 0) N> struct Sz {};
template<int N> struct I {};
#define M1008 1008
#define ID(x) x
#define NEST(x) ID(x)
#define PASTE(a, b) a##b
A<1001> a1001;          // Table O: a number
A<(1002)> a1002;        // Table O: parentheses
A<((1003))> a1003;
A<(M1008)> a1008;       // a literal that a macro gives
A<ID(1009)> a1009;      // a macro's argument
A<NEST(1010)> a1010;    // nested macros
A<PASTE(10, 11)> a1011; // a pasted token
A<FROM_HEADER> h;       // a literal of a macro of a header
A<__cplusplus> cpp;      // a predefined macro's number
A<u'\x404'> c16;        // a character literal
A<true> t;              // a keyword
A<1.5> fl;              // a floating literal
A<nullptr> np;          // nullptr
A<__null> nl;           // __null
// The parenthesis that an operator traps is the operand's own: the literal
// still stands as written.
int sz1 = sizeof((1054));
int sz2 = sizeof (((1058)));
int al1 = alignof((1055));
int al2 = __alignof__((1056));
__typeof__((1059)) tof = 1;
// M5: the two conversions that carry "a literal" (the implicit conversion
// that records only the original type, and the value is unchanged).
Lg<1017> l1017;         // to long
U<1018> u1018;          // to unsigned
Sz<1019> z1019;         // to the type of sizeof
I<u'\x405'> i1029;      // a character literal to int
Lg<4294967295u> big;    // the same value in the signed type
Lg<'\xff'> minus;       // the same value, the sign too
// M5: the conversion of an enumerator's literal initializer to a fixed type
enum class G : unsigned char { R1023 = 201 };
enum Xx : int { C1024 = '\xfe' };
enum Yy : long { D1025 = 4294967294u };
enum Xf : int { C1051 = '\xff' };         // the same value, the sign too
enum Yf : unsigned { D1052 = 4294967295u };
enum Yg : long { D1053 = 4294967295u };
// Table O: an enumeration without a fixed type
enum { E1021 = 1021 };
enum : unsigned { U1022 = 1022u };
enum { TAB = '\t' };
// Table O: an enumerator without '=' is made by increment; an expression
// is kept for the others: none of them is vouched for as a literal.
enum { A1046 = 1046, B1047 };
enum { H1048 = A1046 };
enum { G1049 = -1049 };
// Table O: the braced list that was written, and the zero it leaves
struct P { int a; int b; };
void lists() {
  P p = {1039, 1040};
  int arr[] = {1041};
  int x{1030};
  int y = {1031};
  int z = (int){1032};   // an automatic compound literal
  long w = 1033;         // the cast is recorded: M4
}
// Table O: strings (a token gave them)
#define STR(x) #x
void strings() {
  const char *s1 = "str1035";
  const char *s2 = "ab" "cd1036";
  char s3[] = "x1037";
  const char *s4 = STR(1038);
  const char *s5 = __FILE__;
}
// Table O: what the lexer or the front end gives, no literal expression
[[deprecated("dep1043")]] void dep();
void fn1044() { const char *a = __func__; }
// __func__ straight after a string literal (the token's constant is reused)
void fn1045() {
  const char *b = "x1045";
  const char *cc = __func__;
}
// Table O: a pointer to member
struct Q { int n; };
int Q::*pm = &Q::n;
// Table O: the operand of a user-defined literal
constexpr int operator""_w(unsigned long long) { return 1; }
int udl = 1050_w;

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
