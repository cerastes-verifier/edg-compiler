//type:fn
//options_all:--c++20 --instantiate=used
//remark:[GH #?] Code that spec-only code instantiates is checked as code that is not spec-only
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:9
//match_regex:line 21: error:\s+function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 28: error:\s+function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 34: error:\s+function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 40: error:\s+function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 49: error:\s+function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 55: error:\s+function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 64: error:\s+function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 70: error:\s+function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 76: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// A template is the same code whoever instantiates it first.  When spec-only code (a ghost initializer, a lemma, the
// argument of a registered attribute) instantiates a real template, the instantiation was compiled with the check of
// the names of spec-only entities off, so that a call that overload resolution or argument-dependent lookup resolves
// to a spec-only function (cl(int) below, an overload that the program without the spec-only code does not have) was
// accepted, and the real code that uses the instantiation next called it.  The instantiation is checked as code that is
// not spec-only.  Every case has its own error at the line of the call in the template.

#if TEST_NUMBER == 1
// A function template, instantiated by the initializer of a ghost variable of file scope.
constexpr int cl1(long n) { return 100; }
[[edg::r_ghost(constexpr int cl1(int n) { return 1; })]];
template <class T> constexpr int t1(T x) { return cl1(x); } //!re function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
[[edg::r_ghost(constexpr int gw1 = t1(1))]];
constexpr int r1 = t1(1);
#elif TEST_NUMBER == 2
// A static data member of a class template.
constexpr int cl(long n) { return 100; }
[[edg::r_ghost(constexpr int cl(int n) { return 1; })]];
template <class T> struct W2 { static constexpr int v = cl(T(1)); }; //!re function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
[[edg::r_ghost(int gw2 = W2<int>::v)]];
#elif TEST_NUMBER == 3
// A variable template.
constexpr int cl(long n) { return 100; }
[[edg::r_ghost(constexpr int cl(int n) { return 1; })]];
template <class T> constexpr int vt3 = cl(T(1)); //!re function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
[[edg::r_ghost(int gw3 = vt3<int>)]];
#elif TEST_NUMBER == 4
// A function template with a deduced return type.
int cl(long n) { return 100; }
[[edg::r_ghost(int cl(int n) { return 1; })]];
template <class T> auto t4(T x) { return cl(x); } //!re function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
[[edg::r_ghost(int gw4 = t4(1))]];
#elif TEST_NUMBER == 5
// Argument-dependent lookup finds the spec-only overload.
namespace N5 {
  struct S { };
  constexpr int cl(S, long) { return 100; }
  [[edg::r_ghost(constexpr int cl(S s, int n) { return 1; })]];
}
template <class T> constexpr int t5(T x) { return cl(x, 0); } //!re function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
[[edg::r_ghost(constexpr int gw5 = t5(N5::S()))]];
#elif TEST_NUMBER == 6
// A class template instantiated by a ghost statement in a block.
constexpr int cl(long n) { return 100; }
[[edg::r_ghost(constexpr int cl(int n) { return 1; })]];
template <class T> struct W6 { static constexpr int v = cl(T(1)); }; //!re function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
int f6(int x) {
  [[edg::r_ghost(int g = W6<int>::v)]];
  return x;
}
#elif TEST_NUMBER == 7
// The body of a lemma.
constexpr int cl(long n) { return 100; }
[[edg::r_ghost(constexpr int cl(int n) { return 1; })]];
template <class T> constexpr int t7(T x) { return cl(x); } //!re function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
[[edg::r_ghost(void lem7(int n) { int k = t7(1); })]];
#elif TEST_NUMBER == 8
// The argument of another registered attribute.
constexpr int cl(long n) { return 100; }
[[edg::r_ghost(constexpr int cl(int n) { return 1; })]];
template <class T> struct W8 { static constexpr int v = cl(T(1)); }; //!re function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
[[edg::r_pre(W8<int>::v == 1)]] void pf8(int x);
#elif TEST_NUMBER == 9
// A void lemma overload that the real call of the template would not choose.
void h(long) { }
[[edg::r_ghost(void h(int n) { })]];
template <class T> auto t9(T x) { h(x); return 0; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
[[edg::r_ghost(void lem9(int n) { t9(n); })]];
#endif
