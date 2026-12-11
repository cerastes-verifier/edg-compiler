//type:fp
//options_all:--c++20
//remark:[GH #?] The diagnostics about ordinary variables are as before
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:(line 14:\s+warning:\s+variable\s+"o1"\s+was\s+declared\s+but\s+never\s+referenced|line 21:\s+warning:\s+variable\s+"o2"\s+was\s+set\s+but\s+never\s+used|line 29:\s+warning:\s+transfer\s+of\s+control\s+bypasses\s+initialization\s+of:)
// 12/10/26  [GH #?]
//
// The ordinary variables of the cases of GH-spec-only-quiet keep their warnings.

#if TEST_NUMBER == 1
// An ordinary variable that is unreferenced still has its warning.
int f1(int x) {
  int o1 = x;
  [[edg::r_ghost(int g1 = x)]];
  return x;
}
#elif TEST_NUMBER == 2
// An ordinary variable that is only set still has its warning.
int f2(int x) {
  int o2 = 0;
  o2 = x;
  [[edg::r_ghost(int g2 = x)]];
  return x;
}
#elif TEST_NUMBER == 3
// A switch that a later case jumps into over an ordinary variable still has its warning.
int f3(int x) {
  switch (x) {
    case 1:
      [[edg::r_ghost(int g3 = 2)]];
      [[edg::r_ghost(g3 = 3)]];
      int o3 = 3;
      return o3;
    case 2:
      return 2;
    default:
      return 3;
  }
}
#endif
