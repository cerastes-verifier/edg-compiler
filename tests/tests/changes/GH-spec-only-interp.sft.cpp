//type:fn
//options_all:--c++20 --gnu_version=150000
//cases:9
//remark:[GH #?] Constant evaluation does not run a spec-only statement of a statement expression
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//match_regex:^1 error detected
//match_regex:(line 17: error: expression\s+must\s+have\s+a\s+constant\s+value|line 23: error: expression\s+must\s+have\s+a\s+constant\s+value|line 30: error: expression\s+must\s+have\s+a\s+constant\s+value|line 37: error: expression\s+must\s+have\s+a\s+constant\s+value|line 43: error: expression\s+must\s+have\s+a\s+constant\s+value|line 51: error: expression\s+must\s+have\s+a\s+constant\s+value|line 56: error: expression\s+must\s+have\s+a\s+constant\s+value|line 61: error: expression\s+must\s+have\s+a\s+constant\s+value|line 67: error: expression\s+must\s+have\s+a\s+constant\s+value)
// 12/23/26  [GH #?]
//
// A statement expression of a function that is not constexpr is run by constant
// evaluation, and its block can hold spec-only statements, which the program
// does not have: an evaluation that reaches one fails.  (A constexpr function
// cannot have spec-only code: see GH-spec-only-constexpr.)
#if TEST_NUMBER == 1
// A constexpr variable.
int f() {
  constexpr int k = ({ int r = 1; [[edg::r_ghost(r = 2)]]; r; });
  return k;
}
#elif TEST_NUMBER == 2
// A static_assert.
void f() {
  static_assert(({ int r = 1; [[edg::r_ghost(r = 2)]]; r; }) == 2);
}
#elif TEST_NUMBER == 3
// An array bound: the array becomes a variable-length array, so its size is
// not a constant.
void f() {
  int a[({ int r = 1; [[edg::r_ghost(r = 2)]]; r; })];
  static_assert(sizeof(a) == 2 * sizeof(int));
}
#elif TEST_NUMBER == 4
// A const int that would be folded.
void f() {
  const int k = ({ int r = 1; [[edg::r_ghost(r = 2)]]; r; });
  int a[k];
  static_assert(sizeof(a) == 2 * sizeof(int));
}
#elif TEST_NUMBER == 5
// A case label.
void f(int x) {
  switch (x) {
  case ({ int r = 1; [[edg::r_ghost(r = 2)]]; r; }): break;
  case 1: break;
  }
}
#elif TEST_NUMBER == 6
// A constexpr lemma that a spec-only statement calls.
[[edg::r_ghost(constexpr int lem(int &x) { x = 2; return x; })]];
void f() {
  static_assert(({ int r = 1; [[edg::r_ghost(lem(r))]]; r; }) == 2);
}
#elif TEST_NUMBER == 7
// A spec-only declaration whose initializer changes a variable.
void f() {
  static_assert(({ int r = 1; [[edg::r_ghost(int g = (r = 2))]]; r; }) == 2);
}
#elif TEST_NUMBER == 8
// A spec-only declaration with a constant initializer.
void f() {
  constexpr int k = ({ [[edg::r_ghost(int g = 2)]]; 1; });
}
#elif TEST_NUMBER == 9
// The initializer of a static constant.
int f() {
  static const int k = ({ int r = 1; [[edg::r_ghost(r = 2)]]; r; });
  static_assert(k == 2);
  return k;
}
#endif /* TEST_NUMBER */
