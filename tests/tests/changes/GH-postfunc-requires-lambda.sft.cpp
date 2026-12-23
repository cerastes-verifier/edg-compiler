//type:fn
//options_all:--c++20 --instantiate=used --no_il_lowering
//remark:[GH #?] No lambda in a requires-expression of a registered attribute of a template
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//cases:19
//match_regex:(line 23: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 27: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 31: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 35: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 39: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 43: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 47: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 51: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 55: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 58: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 62: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 66: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 71: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 75: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 80: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 86: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 90: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 95: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 99: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution))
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
#elif TEST_NUMBER == 12
// A friend that is defined in a class template.
template<class T> struct C { friend int fr(C c, T x) Q(!requires { requires [] { return sizeof(decltype(x)) > 0; }(); }) { return 0; } };
int u() { C<int> c; return fr(c, 1); }
#elif TEST_NUMBER == 13
// A member that is defined outside its class template.
template<class T> struct C { int m(T x); };
template<class T> int C<T>::m(T x) Q(!requires { requires [] { return sizeof(decltype(x)) > 0; }(); }) { return 0; }
int u() { C<int> c; return c.m(1); }
#elif TEST_NUMBER == 14
// An abbreviated function template, the attribute before the declaration.
Q(!requires { requires [] { return sizeof(int) > 0; }(); }) int f(auto x, int n);
int u() { return f(1, 2); }
#elif TEST_NUMBER == 15
// The attribute after the declarator-id, before the parameter that makes
// the declaration a template.
int f Q(!requires { requires [] { return sizeof(int) > 0; }(); }) (auto x, int n);
int u() { return f(1, 2); }
#elif TEST_NUMBER == 16
// A lambda that a macro expands to.
#define L [] { return sizeof(decltype(x)) > 0; }
#define R requires { requires L(); }
template<class T> int f(T x, int n) Q(!R);
int u() { return f(1, 2); }
#elif TEST_NUMBER == 17
// A requires-expression in a requires-expression.
template<class T> int f(T x, int n) Q(!requires { requires requires { requires [] { return true; }(); }; });
int u() { return f(1, 2); }
#elif TEST_NUMBER == 18
// A lambda in a template argument.
template<bool B> struct Y { static constexpr bool v = B; };
template<class T> int f(T x, int n) Q(!requires { requires Y<[] { return sizeof(decltype(x)) > 0; }()>::v; });
int u() { return f(1, 2); }
#elif TEST_NUMBER == 19
// A lambda in a default argument.
template<class T> int f(T x, int n) Q(!requires { requires [] { auto h = [](int a = [] { return 1; }()) { return a; }; return h() > 0; }(); });
int u() { return f(1, 2); }
#endif
