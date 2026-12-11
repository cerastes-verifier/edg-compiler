//type:fp
//options_all:--gcc --c23
//remark:[GH #?] What stays accepted of the routines that attributes name (C23)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:1
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// The C side of GH-spec-only-implicit-ok.

void real_cleanup(int *p) { }
[[edg::r_ghost(void lem1(int* n) { })]];
void f1(void) {
  int x __attribute__((cleanup(real_cleanup))) = 0;
  [[edg::r_ghost(int g __attribute__((cleanup(lem1))) = 0)]];
}
