//type:fp
//options_all:--c23
//remark:[GH #?] What stays accepted of what spec-only code declares (C23)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:1
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// The C side of GH-spec-only-new-ok.

#define G(x) x
int h(long x) { return 1; }
[[edg::r_ghost(void h2(int x) { })]];
[[edg::r_ghost(G(int g1 = 0))]];
[[edg::r_ghost(static int lem5(int x) { return x; })]];
[[edg::r_ghost(int g2[3])]];
[[edg::r_ghost(int (*g3)(int) = 0)]];
[[edg::r_ghost(const int g5 = 5)]];
[[edg::r_ghost(int lem6(int x) { return x; })]];
int real(void) { return h(1); }
