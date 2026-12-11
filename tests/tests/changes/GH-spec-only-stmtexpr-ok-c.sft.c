//type:fp
//options_all:--gcc --c23
//remark:[GH #?] Statement expressions in real code stay as they are (C23)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:1
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// The C side of GH-spec-only-stmtexpr-ok.

int f1(int x) {
  int y = ({ int t = x + 1; t * 2; });
  [[edg::r_ghost(int g = x + y)]];
  [[edg::r_ghost(g = g + 1)]];
  return ({ if (y) y += 1; y; });
}
