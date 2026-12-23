//type:fn
//options_all:--c++20 --instantiate=used --no_il_lowering
//remark:[GH #?] A class, an enumeration or a default argument in a lambda of a registered attribute
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//cases:17
//match_regex:(line 24: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 28: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 32: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 36: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 40: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 46: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 50: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 54: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 59: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 63: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 67: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 71: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 75: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 79: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 83: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 87: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution)|line 92: error: (a\s+lambda\s+is\s+not\s+permitted\s+in\s+this\s+context|bad\s+attribute\s+argument\s+substitution))
// 12/22/26  [GH #?]
//
// A lambda in the expression of an attribute is scanned again for each instance
// of the template, in a template declaration scope: what a template leaves to
// its instantiation is left undone in the copy.  A default member initializer
// of a local class was lost (L().b was false), an enumerator stayed a value
// of the template, and a default argument was not converted to the type of its
// parameter (a class was not constructed).  A definition of a class, union or
// enumeration, a declaration of an enumeration without a definition and a
// default argument, anywhere in the lambda, are each the substitution error.

#define E(...) [[edg::r_post(__VA_ARGS__)]]
#define Q(...) [[edg::r_pre(__VA_ARGS__)]]
template<class F> constexpr bool g(F) { return true; }
#if TEST_NUMBER == 1
// A local class with a default member initializer (L().b was false).
template<class T> int f(T x, int n) Q([] { struct L { bool b = true; }; return L().b; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 2
// A union.
template<class T> int f(T x, int n) Q([] { union L { bool b = true; int i; }; return L().b; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 3
// A class with no default member initializer is refused too.
template<class T> int f(T x, int n) Q([] { struct L { int b; }; return sizeof(L) == sizeof(int); }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 4
// An enumeration (the value of the lambda stayed dependent).
template<class T> int f(T x, int n) Q([] { enum E { A = sizeof(T) }; return A == 4; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 5
// A default argument of the lambda itself (3.7, not 3).
template<class T> int f(T x, int n) Q([](int a = 3.7) { return a == 3; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 6
// A default argument of a lambda in the body (the constructor was not
// called).
struct W { int v; constexpr W(int v) : v(v) {} };
template<class T> int f(T x, int n) Q([] { auto h = [](W a = 3) { return a.v; }; return h() == 3; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 7
// A default argument of a function declared in the body.
template<class T> int f(T x, int n) Q([] { int h(long, T = 3.7); return sizeof(h(0)) == sizeof(int); }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 8
// A member template.
struct S { template<class T> int m(T x) Q([] { struct L { bool b = true; }; return L().b; }()); };
int u() { S s; return s.m(1); }
#elif TEST_NUMBER == 9
// An enumeration that is declared without a definition (sizeof stayed
// dependent).
template<class T> int f(T x, int n) Q([] { enum E : int; return sizeof(E) == 4; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 10
// A scoped one.
template<class T> int f(T x, int n) Q([] { enum class E; return sizeof(E) == 4; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 11
// A scoped one whose underlying type names the template parameter.
template<class T> int f(T x, int n) Q([] { enum class E : T; return sizeof(E) == sizeof(T); }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 12
// An unnamed class.
template<class T> int f(T x, int n) Q([] { struct { bool b = true; } l; return l.b; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 13
// A scoped enumeration.
template<class T> int f(T x, int n) Q([] { enum class E { A = sizeof(T) }; return int(E::A) == 4; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 14
// A default argument in an init-capture.
template<class T> int f(T x, int n) Q([h = [](int a = 3.7) { return a; }] { return h() == 3; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 15
// In the exception specification.
template<class T> int f(T x, int n) Q([]() noexcept([](int a = 3.7) { return a == 3; }()) { return true; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 16
// In the return type.
template<class T> int f(T x, int n) Q([]() -> decltype([](int a = 3.7) { return a; }()) { return 3; }() == 3);
int u() { return f(1, 2); }
#elif TEST_NUMBER == 17
// In a template argument.
template<bool B> struct Y { static constexpr bool v = B; };
template<class T> int f(T x, int n) Q([] { return Y<[](int a = 3.7) { return a == 3; }()>::v; }());
int u() { return f(1, 2); }
#endif
