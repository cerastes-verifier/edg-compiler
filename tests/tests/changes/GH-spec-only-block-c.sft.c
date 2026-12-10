//type:fn
//options_all:--c23
//remark:[GH #?] Errors in spec-only code in a block in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:19
//match_regex:(line 15: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 20: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 25: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 30: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 35: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 40: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 45: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 50: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 55: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 60: error:\s+extraneous\s+tokens\s+injected\s+after\s+statement|line 65: error:\s+spec-only\s+code\s+cannot\s+start\s+with\s+an\s+attribute|line 69: error:\s+spec-only\s+code\s+cannot\s+start\s+with\s+an\s+attribute|line 73: error:\s+the\s+spec-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+the\s+body\s+of\s+a\s+statement|line 78: error:\s+the\s+spec-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+the\s+body\s+of\s+a\s+statement|line 83: error:\s+the\s+spec-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+the\s+body\s+of\s+a\s+statement|line 88: error:\s+the\s+spec-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+the\s+body\s+of\s+a\s+statement|line 93: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 98: error:\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+written\s+with\s+another\s+attribute\s+that\s+has\s+spec-only\s+code|line 103: error:\s+expected\s+a\s+declaration)
//match_regex:^1 error detected in the compilation
// 12/10/26  [GH #?]
//
// The same as GH-spec-only-block in C23.

#if TEST_NUMBER == 1
// A typedef is not a declaration of variables.
void f1(int x) {
  [[edg::r_ghost(typedef int T1)]];
}
#elif TEST_NUMBER == 2
// A class definition with a variable declared by the same declaration.
void f2(int x) {
  [[edg::r_ghost(struct S2 { int a; } s2 = { 1 })]];
}
#elif TEST_NUMBER == 3
// An enumeration definition with a variable declared by the same declaration.
void f3(int x) {
  [[edg::r_ghost(enum E3 { A3 } e3 = A3)]];
}
#elif TEST_NUMBER == 4
// Two declarators.
void f4(int x) {
  [[edg::r_ghost(int a4 = 1, b4 = 2)]];
}
#elif TEST_NUMBER == 5
// A declaration of a function.
void f5(int x) {
  [[edg::r_ghost(void lm5(int))]];
}
#elif TEST_NUMBER == 6
// A statement that is not an expression.
void f6(int x) {
  [[edg::r_ghost(if (x) { })]];
}
#elif TEST_NUMBER == 7
// A return statement.
void f7(int x) {
  [[edg::r_ghost(return)]];
}
#elif TEST_NUMBER == 8
// A compound statement.
void f8(int x) {
  [[edg::r_ghost({ x = 1; })]];
}
#elif TEST_NUMBER == 9
// A labeled statement: the attribute that marks the code does not apply to a label.
void f9(int x) {
  [[edg::r_ghost(lbl9: x = 1)]];
}
#elif TEST_NUMBER == 10
// Two statements.
void f10(int x) {
  [[edg::r_ghost(x = 1; x = 2)]];
}
#elif TEST_NUMBER == 11
// Code that starts with an attribute.
void f11(int x) {
  [[edg::r_ghost([[gnu::unused]] int u11 = 1)]];
}
#elif TEST_NUMBER == 12
// Code that starts with an attribute, at file scope.
[[edg::r_ghost([[gnu::unused]] int u11b = 1)]];
#elif TEST_NUMBER == 13
// As the dependent statement of an if.
void f12(int x) {
  if (x) [[edg::r_ghost(x = 1)]];
}
#elif TEST_NUMBER == 14
// As the dependent statement of an else.
void f13(int x) {
  if (x) { } else [[edg::r_ghost(x = 1)]];
}
#elif TEST_NUMBER == 15
// As the body of a for statement.
void f14(int x) {
  for (int i = 0; i < x; ++i) [[edg::r_ghost(x = 1)]];
}
#elif TEST_NUMBER == 16
// As the body of a while statement.
void f15(int x) {
  while (x) [[edg::r_ghost(x = 1)]];
}
#elif TEST_NUMBER == 17
// On a statement that is not a null statement.
void f16(int x) {
  [[edg::r_ghost(x = 1)]] x = 2;
}
#elif TEST_NUMBER == 18
// Two attributes that have spec-only code on one null statement.
void f17(int x) {
  [[edg::r_ghost(x = 1), edg::r_ghost(x = 2)]];
}
#elif TEST_NUMBER == 19
// No code.
void f18(int x) {
  [[edg::r_ghost()]];
}
#endif
