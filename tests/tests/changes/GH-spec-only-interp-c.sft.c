//type:fn
//options_all:--c23 --gnu_version=150000
//cases:3
//remark:[GH #?] Constant evaluation does not run a spec-only statement of a statement expression
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//match_regex:^1 error detected
//match_regex:(line 15: error: expression\s+must\s+have\s+a\s+constant\s+value|line 21: error: expression\s+must\s+have\s+a\s+constant\s+value|line 28: error: expression\s+must\s+have\s+a\s+constant\s+value)
// 12/23/26  [GH #?]
//
// See GH-spec-only-interp, in C, where such an expression was not a constant
// before either.
#if TEST_NUMBER == 1
// A block-scope enumerator.
void f(void) {
  enum { E = ({ int r = 1; [[edg::r_ghost(r = 2)]]; r; }) };
}
#elif TEST_NUMBER == 2
// A case label.
void f(int x) {
  switch (x) {
  case ({ int r = 1; [[edg::r_ghost(r = 2)]]; r; }): break;
  case 1: break;
  }
}
#elif TEST_NUMBER == 3
// A static assertion.
void f(void) {
  static_assert(({ int r = 1; [[edg::r_ghost(r = 2)]]; r; }) == 2);
}
#endif /* TEST_NUMBER */
