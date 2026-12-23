//type:fn
//options_all:--c++20 --instantiate=used --no_il_lowering
//remark:[GH #?] An error anywhere in a lambda of a registered attribute makes the substitution fail
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//cases:28
//match_regex:(line 31: error: bad\s+attribute\s+argument\s+substitution|line 35: error: bad\s+attribute\s+argument\s+substitution|line 39: error: bad\s+attribute\s+argument\s+substitution|line 43: error: bad\s+attribute\s+argument\s+substitution|line 47: error: bad\s+attribute\s+argument\s+substitution|line 51: error: bad\s+attribute\s+argument\s+substitution|line 55: error: identifier\s+"x"\s+is\s+undefined|line 59: error: identifier\s+"x"\s+is\s+undefined|line 63: error: identifier\s+"x"\s+is\s+undefined|line 68: error: identifier\s+"x"\s+is\s+undefined|line 72: error: identifier\s+"x"\s+is\s+undefined|line 76: error: bad\s+attribute\s+argument\s+substitution|line 80: error: bad\s+attribute\s+argument\s+substitution|line 84: error: identifier\s+"x"\s+is\s+undefined|line 89: error: bad\s+attribute\s+argument\s+substitution|line 93: error: bad\s+attribute\s+argument\s+substitution|line 97: error: bad\s+attribute\s+argument\s+substitution|line 101: error: bad\s+attribute\s+argument\s+substitution|line 105: error: bad\s+attribute\s+argument\s+substitution|line 110: error: bad\s+attribute\s+argument\s+substitution|line 114: error: identifier\s+"x"\s+is\s+undefined|line 118: error: identifier\s+"x"\s+is\s+undefined|line 122: error: bad\s+attribute\s+argument\s+substitution|line 126: error: bad\s+attribute\s+argument\s+substitution|line 131: error: identifier\s+"x"\s+is\s+undefined|line 135: error: name\s+followed\s+by\s+"::"|line 140: error: bad\s+attribute\s+argument\s+substitution|line 144: error: bad\s+attribute\s+argument\s+substitution)
// 12/22/26  [GH #?]
//
// A lambda in the expression of an attribute is scanned again for each
// instance of the template.  An error anywhere in it (a parameter's type, the
// return type, the exception specification, the body) makes the substitution
// fail, also when the lambda is not called and no part of the expression is in
// error, and when the error is suppressed (as that of a decltype in such a
// scan).  An error in the body is issued as it is for any function body; an
// error elsewhere is the substitution error.  A requires-expression in such a
// lambda cannot be evaluated (the scan has no template arguments to substitute
// into it: it took every requirement as satisfied), so it is the substitution
// error too.  The names of the parameters of the function are not supported in
// such a lambda (see GH-postfunc-subst-error), so they are an error that is
// easy to write.  Before, most of these were accepted with an error type in
// the instance, and some were internal errors.  Every case has its own
// diagnostic; the expression above has an alternative for each case, anchored
// to its line.

#define E(...) [[edg::r_post(__VA_ARGS__)]]
#define Q(...) [[edg::r_pre(__VA_ARGS__)]]
template<class F> constexpr bool g(F) { return true; }
#if TEST_NUMBER == 1
// A parameter of the type decltype(x), the lambda not called.
template<class T> int f(T x, int n) Q(sizeof([](decltype(x) y) { return true; }) > 0);
int u() { return f(1, 2); }
#elif TEST_NUMBER == 2
// The same, the lambda passed (an internal error before).
template<class T> int f(T x, int n) Q(g([](decltype(n) y) { return y > 0; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 3
// The parameter of a pointer to function type.
template<class T> int f(T x, int n) Q(g([](int (*p)(decltype(x))) { return true; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 4
// A return type.
template<class T> int f(T x, int n) Q(g([]() -> decltype(x) { return 1; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 5
// A return type that names the result.
template<class T> T f(T x) E(r, g([]() -> decltype(r) { return 1; }));
int u() { return f(1); }
#elif TEST_NUMBER == 6
// An exception specification.
template<class T> int f(T x, int n) Q(g([]() noexcept(sizeof(decltype(x)) > 0) { return true; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 7
// A declaration in the body.
template<class T> int f(T x, int n) Q(g([] { decltype(x) a{}; return true; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 8
// The value that the body returns, and so the deduced return type.
template<class T> int f(T x, int n) Q(g([] { return decltype(x){}; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 9
// An array bound in the body (an internal error before).
template<class T> int f(T x, int n) Q(g([] { int a[sizeof(decltype(x))]; return sizeof(a) > 0; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 10
// An array bound that is not in a decltype, in the type of a parameter
// (an internal error before).
template<class T> int f(T x, int n) Q(g([](int (&a)[sizeof(x)]) { return true; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 11
// The same in the return type.
template<class T> int f(T x, int n) Q(g([]() -> int (*)[sizeof(x)] { return nullptr; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 12
// A member template.
struct S { template<class T> int m(T x) Q(g([](decltype(x) y) { return true; })); };
int u() { S s; return s.m(1); }
#elif TEST_NUMBER == 13
// A member template of a class template.
template<class V> struct C { template<class T> int m(T x) Q(g([]() -> decltype(x) { return 1; })); };
int u() { C<int> c; return c.m(1); }
#elif TEST_NUMBER == 14
// A decltype in the body of a lambda in the lambda.
template<class T> int f(T x, int n) Q(g([] { return g([] { decltype(x) a{}; return true; }); }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 15
// A requires-expression (a type requirement that is not satisfied, which
// was taken as satisfied).
template<class T> int f(T x, int n) Q([] { return !requires { typename T::nope; }; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 16
// A requires-expression with a parameter.
template<class T> int f(T x, int n) Q([] { static_assert(!requires(T t) { t.nope(); }); return true; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 17
// A requires-expression that is satisfied is not supported either.
template<class T> int f(T x, int n) Q(g([] { static_assert(requires(T t) { t + 1; }); return true; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 18
// A requires-expression in the type of a parameter.
template<class T> int f(T x, int n) Q(g([](decltype(requires(T t) { t.nope(); }) y) { return true; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 19
// A member template with a requires-expression in the body.
struct S { template<class T> int m(T x) Q([] { return !requires { typename T::nope; }; }()); };
int u() { S s; return s.m(1); }
#elif TEST_NUMBER == 20
// Two instances of one template: the error is issued (once, as the second
// diagnostic is the same as the first).
template<class T> int f(T x, int n) Q(g([](decltype(x) y) { return true; }));
int u() { return f(1, 2) + f(1L, 2); }
#elif TEST_NUMBER == 21
// The parameter of a lambda in the lambda.
template<class T> int f(T x, int n) Q(g([] { return [](decltype(x) y) { return true; }; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 22
// The exception specification of a lambda in the lambda.
template<class T> int f(T x, int n) Q(g([] { return []() noexcept(sizeof(decltype(x)) > 0) { return 1; }; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 23
// An operand that is not evaluated: the other one of a conditional.
template<class T> int f(T x, int n) Q(true ? true : g([](decltype(x) y) { return true; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 24
// An operand that is not evaluated: a decltype.
template<class T> int f(T x, int n) Q(sizeof(decltype(g([](decltype(x) y) { return true; }))) > 0);
int u() { return f(1, 2); }
#elif TEST_NUMBER == 25
// A lambda in a template argument.
template<int N> struct X { static constexpr int v = N; };
template<class T> int f(T x, int n) Q(X<[] { return sizeof(decltype(x)); }()>::v > 0);
int u() { return f(1, 2); }
#elif TEST_NUMBER == 26
// A type that does not exist for the template argument.
template<class T> int f(T x, int n) Q(g([](typename T::type a) { return true; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 27
// A generic lambda after another lambda was scanned again is refused as
// before.
template<class T> int f(T x, int n) Q(g([] { return true; }) && g([](auto v) { return true; }));
int u() { return f(1, 2); }
#elif TEST_NUMBER == 28
// Two attributes.
template<class T> int f(T x) Q(g([]{ return true; })) Q(g([](decltype(x) y){ return true; }));
int u() { return f(1); }
#endif
