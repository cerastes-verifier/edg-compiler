//type:fp
//options_all:--c++20
//remark:[GH #?] What stays accepted around constexpr functions
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// Spec-only code in functions that constant evaluation cannot execute, and constexpr functions and variables next
// to it: the functions that are not constexpr, a constexpr function without spec-only code, a constexpr lemma (the
// code is scanned as a definition, not as a statement of a body), a constexpr variable that the code names.

#if TEST_NUMBER == 1
// A function that is not constexpr, with a constexpr variable and a call of a constexpr function.
constexpr int cf1(int x) { return x + 1; }
int f1(int x) {
  constexpr int k = cf1(2);
  [[edg::r_ghost(int g = k + cf1(x))]];
  [[edg::r_ghost(g = g + 1)]];
  return x + k;
}
static_assert(cf1(1) == 2);
#elif TEST_NUMBER == 2
// A constexpr lemma, and a ghost statement that calls it.
[[edg::r_ghost(constexpr int lem2(int x) { return x + 1; })]];
int f2(int x) {
  [[edg::r_ghost(int g = lem2(x))]];
  return x;
}
#elif TEST_NUMBER == 3
// A member function and a local class of a function that are not constexpr.
struct S3 {
  int m(int y) {
    [[edg::r_ghost(int g = y)]];
    return y;
  }
};
int f3(int x) {
  struct L {
    int m(int y) {
      [[edg::r_ghost(int g = y)]];
      return y;
    }
  };
  return L().m(x);
}
#endif
