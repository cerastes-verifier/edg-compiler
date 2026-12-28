//type:cppbe
//options:--c++20 --clang_version=210108
//remark:[GH #?] The operand of sizeof and alignof inside a function is kept
//match_regex:^  enum \{ E1 = sizeof \(n \+ 101\)\}; $
//match_regex:^  enum E: long \{ E2 = \(sizeof \(n \+ 102\)\)\}; $
//match_regex:^  enum \{ E3 = \(sizeof \(n \+ 103\) \+ \(1\)\), E4 = __alignof__ \(n \+ 104\), E5 = sizeof \(sizeof \(n \+ 105\)\)\}; $
//match_regex:^  char m\[sizeof \(n \+ 106\)\]; $
//match_regex:^  unsigned b: sizeof \(n \+ 107\); $
//match_regex:^  alignas\(sizeof \(n \+ 108\)\) char a; $
//match_regex:^  static_assert\(\(sizeof \(n \+ 109\) > \(0\)\), ""\);$
//match_regex:^  int d = \(sizeof \(n \+ 110\)\); $
//match_regex:^  void g\(int k = sizeof \(n \+ 111\)\) \{ \} $
//match_regex:^  struct I \{ char m\[sizeof \(n \+ 112\)\]; enum \{ E6 = sizeof \(n \+ 113\)\}; \} i; $
//match_regex:^  union U \{ char m\[sizeof \(n \+ 114\)\]; int q; \} u; $
//match_regex:^  enum \{ E7 = sizeof\(int\), E8 = sizeof\(char \[sizeof \(n \+ 115\)\]\)\}; $
//match_regex:^  enum \{ T1 = sizeof\(\(x \+ 201\)\), T2 = sizeof\(T\)\}; $
//match_regex:^  struct L \{ char m\[sizeof\(\(x \+ 202\)\)\]; char o\[sizeof\(T\)\]; \} l; $
//
// Where the value of a sizeof or alignof was a constant made in file scope
// inside a function (an enumerator of a local enumeration; in a local class a
// member's bound, a bit-field's width, alignas, static_assert, a default
// member initializer and a default argument), only the type of an expression
// operand was recorded, and the generated C++ had "sizeof(int)" for each of
// these.
// 12/28/26  [GH #?]

void f(int n) {
  enum { E1 = sizeof(n + 101) };
  enum E : long { E2 = sizeof(n + 102) };
  enum { E3 = sizeof(n + 103) + 1, E4 = alignof(n + 104), E5 = sizeof(sizeof(n + 105)) };
  struct L {
    char m[sizeof(n + 106)];
    unsigned b : sizeof(n + 107);
    alignas(sizeof(n + 108)) char a;
    static_assert(sizeof(n + 109) > 0, "");
    int d = sizeof(n + 110);
    void g(int k = sizeof(n + 111)) { }
    struct I { char m[sizeof(n + 112)]; enum { E6 = sizeof(n + 113) }; } i;
  } l;
  union U { char m[sizeof(n + 114)]; int q; } u;
  enum { E7 = sizeof(int), E8 = sizeof(char[sizeof(n + 115)]) };
}
template<class T> void t(T x) {
  enum { T1 = sizeof(x + 201), T2 = sizeof(T) };
  struct L { char m[sizeof(x + 202)]; char o[sizeof(T)]; } l;
}
template void t<int>(int);
