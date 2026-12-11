//type:fn
//options_all:--gcc --c23
//remark:[GH #?] A statement expression cannot be in spec-only code (C23)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:5
//match_regex:line 15: error:\s+a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code|line 21: error:\s+a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code|line 29: error:\s+a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code|line 35: error:\s+a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code|line 40: error:\s+a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// The C side of GH-spec-only-stmtexpr.

#if TEST_NUMBER == 1
// A return of the real function.
int f1(int x) {
  [[edg::r_ghost(int g = ({ if (x) return 5; 1; }))]]; //!re a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code
  return x;
}
#elif TEST_NUMBER == 2
// A goto to a label of the real function.
int f2(int x) {
  [[edg::r_ghost(int g = ({ if (x) goto out; 1; }))]]; //!re a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code
  x = 7;
out:
  return x;
}
#elif TEST_NUMBER == 3
// A static variable.
int f3(int x) {
  [[edg::r_ghost(int g = ({ static int st = 4; st++; }))]]; //!re a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code
  return x;
}
#elif TEST_NUMBER == 4
// Types and an enumerator.
int f4(int x) {
  [[edg::r_ghost(int g = ({ struct ST { int a; } s = { 1 }; typedef int TD; enum { EN = 9 }; s.a; }))]]; //!re a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code
  return x;
}
#elif TEST_NUMBER == 5
// A variable of file scope.
[[edg::r_ghost(int g5 = ({ 1; }))]]; //!re a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code
#endif
