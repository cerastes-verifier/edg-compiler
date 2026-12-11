//type:fn
//options_all:--gcc --c23
//remark:[GH #?] A spec-only routine that real code names through the cleanup attribute (C23)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:1
//match_regex:line 14: error:\s+(function|variable)\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// The C side of GH-spec-only-implicit (C has no new-expression).

[[edg::r_ghost(void lem1(int* n) { })]];
void f1(void) {
  int x __attribute__((cleanup(lem1))) = 0; //!re (function|variable)\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
