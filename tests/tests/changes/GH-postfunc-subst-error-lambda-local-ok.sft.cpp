//type:fp
//options_all:--c++20 --instantiate=used --no_il_lowering
//remark:[GH #?] Classes and default arguments that are not declared in the lambda
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//cases:3
// 12/22/26  [GH #?]
//
// The accepted companions of GH-postfunc-subst-error-lambda-local.

#define Q(...) [[edg::r_pre(__VA_ARGS__)]]
#if TEST_NUMBER == 1
// Classes, enumerations and default arguments that are declared outside the
// lambda, also ones that are instantiated while it is scanned.
template<class T> struct S {
  enum E { A = sizeof(T) };
  struct N { T k = 5; };
  T v = 3;
  constexpr T get(T a = 2) const { return v + a; }
};
template<class T> constexpr int e() { enum { A = 2 }; struct L { int b = 3; }; return A + L{}.b; }
template<class T> int f(T x, int n) Q([] { S<T> s; typename S<T>::N m; return s.get() == 5 && m.k == 5 && S<T>::A == sizeof(T) && e<T>() == 5; }());
int u() { return f(1, 2); }
#elif TEST_NUMBER == 2
// A function that is not a template.
int f(int x) Q([](int a = 3.7) { struct L { bool b = true; }; return a == 3 && L().b; }());
int u() { return f(1); }
#elif TEST_NUMBER == 3
// A member of a class template that is not a template.
template<class T> struct C { int m(T x) Q([](int a = 3.7) { return a == 3; }()); };
int u() { C<int> c; return c.m(1); }
#endif
