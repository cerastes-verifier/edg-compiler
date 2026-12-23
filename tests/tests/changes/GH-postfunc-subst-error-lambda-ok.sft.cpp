//type:fp
//options_all:--c++20 --instantiate=used --no_il_lowering
//remark:[GH #?] A lambda of a registered attribute that has no error is substituted
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//cases:9
// 12/22/26  [GH #?]
//
// The accepted companions of GH-postfunc-subst-error-lambda: lambdas in the
// expression of an attribute of a template whose types and bodies have no
// error, among them ones whose scan meets an error that is not one of the
// lambda (a deduction failure in a function that the body calls).

#define Q(...) [[edg::r_pre(__VA_ARGS__)]]
template<class F> constexpr bool g(F) { return true; }
#if TEST_NUMBER == 1
// A capture default that captures nothing.
template<class T> int f(T x, int n) Q([&] { return true; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 2
// Parameter and return types that name a template parameter.
template<class T> int f(T x, int n) Q([](T a, int (*p)[sizeof(T)]) { return a > 0 && p == nullptr; }(x, nullptr));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 3
// A decltype of a template parameter in the declaration and in the body.
template<class T> int f(T x, int n) Q([](decltype(T{}) a) -> decltype(T{} < 1) { decltype(a) b = a; return b < 1; }(x));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 4
// A function template whose decltype fails in the deduction, called in the
// body: the failure is a deduction failure, not an error of the lambda.
template<class U> auto h(U u) -> decltype(u.nope(), true) { return true; }
bool h(...) { return false; }
template<class T> int f(T x, int n) Q([] { return h(1) || sizeof(h(1)) > 0; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 5
// The same with a lambda in the signature of the function that is called
// (a generic lambda, which in the attribute itself would be an error).
template<class U> auto h(U u) -> decltype([]<class V>(V v) { return v; }(u), true) { return true; }
template<class T> int f(T x, int n) Q([] { return h(1); }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 6
// A function template with a requires-clause, called in the body.
template<class U> int k(U) requires requires(U u) { u + 1; } { return 1; }
int k(...) { return 2; }
struct S {};
template<class T> int f(T x, int n) Q([] { return k(1) > 0 && k(S()) > 0; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 7
// Concepts, satisfied and not.
template<class T> concept C = requires(T t) { t.nope(); };
template<class T> concept D = requires(T t) { t + 1; };
template<class T> int f(T x, int n) Q([] { static_assert(!C<T> && D<T>); return !C<T> && D<T>; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 8
// A requires-expression in the attribute itself.
template<class T> int f(T x, int n) Q(!requires(T t) { t.nope(); });
int u() { return f(1, 2); }
#elif TEST_NUMBER == 9
// A member of a class template that is not a template: the names of the
// parameters of the function are found.
template<class T> struct C { int m(T x) Q(g([](decltype(x) y) { return true; })); };
int u() { C<int> c; return c.m(1); }
#endif
