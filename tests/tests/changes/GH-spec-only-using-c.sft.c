//type:fn
//options_all:--c23
//remark:[GH #?] Spec-only code cannot declare again an entity that exists, and does not mark one (C23)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:line 19: error:\s+variable\s+"w1"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it|line 23: error:\s+function\s+"h3"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it|line 28: error:\s+variable\s+"g4"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// The C side of GH-spec-only-using (C has no using-declaration): a declaration that resolves to an entity that exists
// is an error, and the entity is not marked, so that its uses are not errors of their own.

int w1;
int h3(void);
int g4 = 1;

#if TEST_NUMBER == 1
// A declaration of a variable that exists.
[[edg::r_ghost(extern int w1)]]; //!re variable\s+"w1"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
int after1(void) { return w1; }
#elif TEST_NUMBER == 2
// A definition of a function that is declared.
[[edg::r_ghost(int h3(void) { return 1; })]]; //!re function\s+"h3"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
int after2(void) { return h3(); }
#elif TEST_NUMBER == 3
// A declaration of a variable of a block that exists (a block extern).
int f4(void) {
  [[edg::r_ghost(extern int g4)]]; //!re variable\s+"g4"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again
  return g4;
}
#endif
