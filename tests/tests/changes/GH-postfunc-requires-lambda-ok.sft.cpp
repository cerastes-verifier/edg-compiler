//type:fp
//options_all:--c++20 --instantiate=used --no_il_lowering
//remark:[GH #?] A lambda beside a requires-expression, and one in a non-template
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//cases:4
// 12/22/26  [GH #?]
//
// The accepted companions of GH-postfunc-requires-lambda.

#define Q(...) [[edg::r_pre(__VA_ARGS__)]]
#if TEST_NUMBER == 1
// A requires-expression in a lambda of the attribute of a function that is
// not a template.
int f(int x, int n) Q(requires { requires [] { return sizeof(decltype(x)) > 0; }(); });
int u() { return f(1, 2); }
#elif TEST_NUMBER == 2
// A requires-expression with no lambda in the attribute of a template.
template<class T> int f(T x) Q(requires(T t) { t + 1; } && !requires { typename T::nope; });
int u() { return f(1); }
#elif TEST_NUMBER == 3
// A lambda beside a requires-expression, and one after it.
template<class T> int f(T x) Q([] { return true; }() && requires(T t) { t + 1; } && [] { return true; }());
int u() { return f(1); }
#elif TEST_NUMBER == 4
// A concept whose definition has a lambda, named in the attribute.
template<class T> concept C = requires { requires [] { return true; }(); };
template<class T> int f(T x) Q(C<T>);
int u() { return f(1); }
#endif
