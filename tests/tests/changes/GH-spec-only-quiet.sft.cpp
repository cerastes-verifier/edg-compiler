//type:fn
//options_all:--c++20
//remark:[GH #?] No unreferenced or jump-over-initialization diagnostics for spec-only variables
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:6
//match_regex:\A(?![\s\S]*(error|warning))
// 12/10/26  [GH #?]
//
// A spec-only variable is not in the program that is compiled without spec-only code: nothing is said about it
// being unreferenced or only set (its uses are in spec-only code), and a jump over it (a case label of a switch, a
// goto) is fine.  The test requires that the output has no warning and no error.

#if TEST_NUMBER == 1
// A ghost local that code never refers to is not unreferenced.
int f1(int x) {
  [[edg::r_ghost(int g1 = x)]];
  return x;
}
#elif TEST_NUMBER == 2
// A ghost local that is only written is not set but never used.
int f2(int x) {
  [[edg::r_ghost(int g2 = 0)]];
  [[edg::r_ghost(g2 = g2 + 1)]];
  return x;
}
#elif TEST_NUMBER == 3
// A ghost local in a block of a switch that a later case jumps over.
int f3(int x) {
  switch (x) {
    case 1:
      [[edg::r_ghost(int g3 = 2)]];
      [[edg::r_ghost(g3 = 3)]];
      return 1;
    case 2:
      return 2;
    default:
      return 3;
  }
}
#elif TEST_NUMBER == 4
// A goto that jumps over a ghost local.
int f4(int x) {
  if (x) goto done;
  [[edg::r_ghost(int g4 = 2)]];
  [[edg::r_ghost(g4 = 3)]];
  x = x + 1;
  done:
  return x;
}
#elif TEST_NUMBER == 5
// A goto that jumps back over a ghost local.
int f5(int x) {
  again:
  [[edg::r_ghost(int g5 = 2)]];
  [[edg::r_ghost(g5 = 3)]];
  if (--x > 0) goto again;
  return x;
}
#elif TEST_NUMBER == 6
// A lemma that nothing calls, and a ghost variable that nothing uses.
[[edg::r_ghost(void lem6(int n) { })]];
[[edg::r_ghost(int gv6 = 1)]];
int f6(int x) {
  return x;
}
#endif
