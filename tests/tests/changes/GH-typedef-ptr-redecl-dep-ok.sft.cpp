//type:fp
//options_all:--c++20
//remark:[GH #?] A typedef of a dependent type declared again without attributes or with equivalent ones
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/23/26  [GH #?]
//
// Dependent types that are declared twice are accepted when neither has
// attributes of a function type, or both have equivalent ones at the same
// places.

typedef int F(int x) [[edg::r_tpre(x > 0)]];
typedef int H(int y) [[edg::r_tpre(y > 0)]];
template<class P, class Q> struct W {};
template<class U> void g() {
  typedef U T1;
  typedef int (*T1)(int);
  typedef void (*T2)(U, F *);
  typedef void (*T2)(U, H *);
  typedef W<U, F *> T3;
  typedef W<U, H *> T3;
  typedef typename U::X *T4;
  typedef typename U::X *T4;
  typedef decltype(U()) T5;
  typedef decltype(U()) T5;
  typedef void (*T6)(U);
  typedef void (*T6)(U, int);
  typedef W<U, int> T7;
  typedef W<int, U> T7;
}
