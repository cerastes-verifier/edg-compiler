//type:fn
//options_all:--c++20 --instantiate=used --no_il_lowering
//remark:[GH #?] No lambda in a requires-expression of a registered attribute of a template
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//cases:11
//match_regex:(line 23: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 27: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 31: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 35: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 39: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 43: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 47: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 51: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 55: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 58: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 62: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution))
// 12/22/26  [GH #?]
//
// A requires-expression in the expression of an attribute of a template is
// evaluated again, from its representation, when the declaration of an
// instance is scanned again.  A lambda in it is then copied without the checks
// of the substitution of an attribute: the instance got an error type and no
// diagnostic, and the value of the expression was wrong (and some were internal
// errors).  Such a lambda is an error where the template is declared, whether
// or not it is instantiated.

#define E(...) [[edg::r_post(__VA_ARGS__)]]
#define Q(...) [[edg::r_pre(__VA_ARGS__)]]
template<class F> constexpr bool g(F) { return true; }
#if TEST_NUMBER == 1
// A nested requirement.
template<class T> int f(T x, int n) Q(requires { requires [] { return sizeof(decltype(x)) > 0; }(); });
int u() { return f(1, 2); }
#elif TEST_NUMBER == 2
// The same negated: the value was true, and C++ says false.
template<class T> int f(T x, int n) Q(!requires { requires [] { return sizeof(decltype(x)) > 0; }(); });
int u() { return f(1, 2); }
#elif TEST_NUMBER == 3
// A lambda passed to a function.
template<class T> int f(T x, int n) Q(!requires { requires g([] { return sizeof(decltype(x)) > 0; }); });
int u() { return f(1, 2); }
#elif TEST_NUMBER == 4
// A lambda with a parameter (an internal error before).
template<class T> int f(T x, int n) Q(requires { requires g([](int a) { return true; }); });
int u() { return f(1, 2); }
#elif TEST_NUMBER == 5
// A lambda that names another parameter.
template<class T> int f(T x, int n) Q(requires { requires [] { return sizeof(decltype(n)) > 0; }(); });
int u() { return f(1, 2); }
#elif TEST_NUMBER == 6
// A lambda that names the result.
template<class T> T f(T x) E(r, requires { requires [] { return sizeof(decltype(r)) > 0; }(); });
int u() { return f(1); }
#elif TEST_NUMBER == 7
// A member of a class template that is not a template.
template<class T> struct C { int m(T x) Q(requires { requires [] { return sizeof(decltype(x)) > 0; }(); }); };
int u() { C<int> c; return c.m(1); }
#elif TEST_NUMBER == 8
// A member template.
struct S { template<class T> int m(T x) Q(requires { requires [] { return sizeof(decltype(x)) > 0; }(); }); };
int u() { S s; return s.m(1); }
#elif TEST_NUMBER == 9
// A template that is not instantiated.
template<class T> int f(T x) Q(requires { [] {}(); });
#elif TEST_NUMBER == 10
// An abbreviated function template.
int f(auto x) Q(requires { requires [] { return true; }(); });
int u() { return f(1); }
#elif TEST_NUMBER == 11
// A lambda in a lambda of the requires-expression.
template<class T> int f(T x) Q(requires { requires [] { return [] { return true; }(); }(); });
int u() { return f(1); }
#endif
