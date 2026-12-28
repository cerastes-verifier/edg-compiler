//type:cppbe
//options:--c23 --clang_version=210108
//remark:[GH #?] The operand of sizeof and alignof inside a function is kept (C)
//match_regex:^  enum \{ E1 = sizeof \(n \+ 101\)\}; $
//match_regex:^  enum E: long \{ E2 = \(sizeof \(n \+ 102\)\)\}; $
//match_regex:^  enum \{ E3 = \(sizeof \(n \+ 103\) \+ \(1\)\), E4 = __alignof__ \(n \+ 104\), E5 = sizeof \(sizeof \(n \+ 105\)\)\}; $
//match_regex:^  char m\[sizeof \(n \+ 106\)\]; $
//match_regex:^  unsigned b: sizeof \(n \+ 107\); $
//match_regex:^  _Alignas\(sizeof \(n \+ 108\)\) char a; $
//match_regex:^  _Static_assert\(\(sizeof \(n \+ 109\) > \(0\)\), ""\);$
//match_regex:^  union U \{ char m\[sizeof \(n \+ 110\)\]; int q; \} u; $
//match_regex:^  void p\(int c, char  q\[sizeof \(n \+ 111\)\]\); $
//match_regex:^  enum \{ E6 = sizeof\(int\), E7 = sizeof\(char \[sizeof \(n \+ 112\)\]\)\}; $
//match_regex:^  enum \{ E8 = sizeof\(__typeof__\(n \+ 113\)\)\}; $
//
// See GH-sizeof-operand.
// 12/28/26  [GH #?]

void f(int n) {
  enum { E1 = sizeof(n + 101) };
  enum E : long { E2 = sizeof(n + 102) };
  enum { E3 = sizeof(n + 103) + 1, E4 = _Alignof(n + 104), E5 = sizeof(sizeof(n + 105)) };
  struct L {
    char m[sizeof(n + 106)];
    unsigned b : sizeof(n + 107);
    _Alignas(sizeof(n + 108)) char a;
    static_assert(sizeof(n + 109) > 0, "");
  } l;
  union U { char m[sizeof(n + 110)]; int q; } u;
  void p(int c, char q[sizeof(n + 111)]);
  enum { E6 = sizeof(int), E7 = sizeof(char[sizeof(n + 112)]) };
  enum { E8 = sizeof(__typeof__(n + 113)) };
}
