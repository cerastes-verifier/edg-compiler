//type:fn
//options_all:--g++ --c++20
//remark:[GH #?] A statement expression cannot be in spec-only code
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:8
//match_regex:line 19: error:\s+a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code|line 25: error:\s+a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code|line 33: error:\s+a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code|line 39: error:\s+a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code|line 45: error:\s+a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code|line 50: error:\s+a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code|line 53: error:\s+a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code|line 56: error:\s+a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// The statements of a statement expression are real statements of the function: a return, a goto to a label of the
// function, a static variable, a type.  Spec-only code is an expression or a declaration, never statements: a
// statement expression in it is an error (in the code of a lemma too, and in the argument of another registered
// attribute).  Every case has its own error at its own line.

int g0(int x);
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
// A type.
int f4(int x) {
  [[edg::r_ghost(int g = ({ struct ST { int a; } s = { 1 }; s.a; }))]]; //!re a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code
  return x;
}
#elif TEST_NUMBER == 5
// An expression statement.
int f5(int x) {
  [[edg::r_ghost(x = ({ 1; }))]]; //!re a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code
  return x;
}
#elif TEST_NUMBER == 6
// A variable of file scope.
[[edg::r_ghost(int g6 = ({ 1; }))]]; //!re a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 7
// The body of a lemma.
[[edg::r_ghost(int lem7(int x) { return ({ x; }); })]]; //!re a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 8
// The argument of another registered attribute.
[[edg::r_pre(({ 1; }) > 0)]] void f8(int x); //!re a\s+statement\s+expression\s+cannot\s+be\s+in\s+spec\-only\s+code
#endif
