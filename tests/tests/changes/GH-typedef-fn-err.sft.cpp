//type:fn
//options_all:--c++20
//remark:[GH #?] Where a registered attribute cannot describe the function type of a typedef
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:24
//match_regex:(line 17: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 20: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 23: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 27: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 31: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 37: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 44: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 52: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 58: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 61: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 64: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 67: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 70: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 73: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 76: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 79: error: attribute\s+"edg::r_pre"\s+does\s+not\s+apply\s+here|line 82: error: identifier\s+"y"\s+is\s+undefined|line 87: error: no\s+operator\s+">"\s+matches\s+these\s+operands|line 90: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 93: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 96: error: identifier\s+"x"\s+is\s+undefined|line 99: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 102: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 105: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here)
// 12/21/26  [GH #?]
//
// An attribute with the flag RAF_TYPEDEF_FUNCTION_TYPE appertains to the
// function type of a typedef only in the positions of GH-typedef-fn.  In
// every other position it is an error, as it is for any attribute of a
// function.  The regular expression has an alternative for each case,
// anchored to the line of its error.

#if TEST_NUMBER == 1
// A pointer to function.
typedef int (*pf1)(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 2
// A reference to function.
typedef int (&rf2)(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 3
// A pointer to member function.
struct A3; typedef int (A3::*pmf3)(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 4
// An alias-declaration.

using F4 = int(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 5
// A typedef in a function body.
void f5(void) {
  typedef int F5(int x) [[edg::r_tpre(x > 0)]];
}
#elif TEST_NUMBER == 6
// A member typedef.
struct S6 {

  typedef int F6(int x) [[edg::r_tpre(x > 0)]];
};
#elif TEST_NUMBER == 7
// A member typedef of a class template, with an instantiation that names it.
template<class T> struct S7 {


  typedef int F7(T x) [[edg::r_tpre(x > 0)]];
};
S7<int>::F7 *p7;
#elif TEST_NUMBER == 8
// A typedef in a function template.
template<class T> void f8(T t) {


  typedef int F8(T x) [[edg::r_tpre(x > 0)]];
  F8 *p8;
}
void g8() { f8(1); }
#elif TEST_NUMBER == 9
// Two names, the attribute on the first declarator.
typedef int F9(int x) [[edg::r_tpre(x > 0)]], G9(int);
#elif TEST_NUMBER == 10
// Two names, the attribute on the second declarator.
typedef int G10(int), F10(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 11
// A function type and a pointer in one declaration.
typedef int F11(int x) [[edg::r_tpre(x > 0)]], *pi11;
#elif TEST_NUMBER == 12
// A function that returns a pointer to function: the outer parameter list.
typedef int (*F12(int y))(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 13
// A function that returns a pointer to function: the inner parameter list.
typedef int (*F13(int x) [[edg::r_tpre(x > 0)]])(char c);
#elif TEST_NUMBER == 14
// The name is in parentheses.
typedef int (F14)(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 15
// The function declarator is in parentheses.
typedef int (F15(int x) [[edg::r_tpre(x > 0)]]);
#elif TEST_NUMBER == 16
// An attribute without the flag.
typedef int F16(int x) [[edg::r_pre(x > 0)]];
#elif TEST_NUMBER == 17
// An argument that names nothing.
typedef int F17(int x) [[edg::r_tpre(y > 0)]];
#elif TEST_NUMBER == 18
// An argument that is not a condition.
struct S18 {};

typedef int F18(S18 s) [[edg::r_tpre(s > 0)]];
#elif TEST_NUMBER == 19
// The parameter of a typedef is a declaration of its own.
typedef void F19(int cb(int y) [[edg::r_tpre(y > 0)]]);
#elif TEST_NUMBER == 20
// A type-id in a template argument.
template<class T> struct A20 {}; typedef A20<int(int x) [[edg::r_tpre(x > 0)]]> F20;
#elif TEST_NUMBER == 21
// The attribute in front of the declaration cannot name the parameters.
[[edg::r_tpre(x > 0)]] typedef int F21(int x);
#elif TEST_NUMBER == 22
// After the declarator-id the attribute appertains to the typedef name.
typedef int F22 [[edg::r_tpre(1)]] (int x);
#elif TEST_NUMBER == 23
// A pointer to function in a trailing return type.
typedef auto F23(int) -> int (*)(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 24
// The type-id of a cast.
int n24 = sizeof((int (*)(int x) [[edg::r_tpre(x > 0)]])0);
#endif
