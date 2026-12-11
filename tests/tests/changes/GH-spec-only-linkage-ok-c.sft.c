//type:fp
//options_all:--c23
//remark:[GH #?] What stays accepted of the storage of spec-only code (C23)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:1
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// The C side of GH-spec-only-linkage-ok: C has no linkage specification; the storage classes of the code are fine.

[[edg::r_ghost(extern int g1)]];
[[edg::r_ghost(static int lem1(int x) { return x; })]];
int real(int x) { return x; }
