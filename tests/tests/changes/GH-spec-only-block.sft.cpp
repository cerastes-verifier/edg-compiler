//type:fn
//options_all:--c++20 --instantiate=used --clang_version=210108
//remark:[GH #?] Errors in spec-only code in a block
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:24
//match_regex:(line 17: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 22: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 27: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 32: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 37: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 42: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 47: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 52: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 57: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 62: error:\s+extraneous\s+tokens\s+injected\s+after\s+statement|line 67: error:\s+spec-only\s+code\s+cannot\s+start\s+with\s+an\s+attribute|line 71: error:\s+spec-only\s+code\s+cannot\s+start\s+with\s+an\s+attribute|line 75: error:\s+the\s+spec-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+the\s+body\s+of\s+a\s+statement|line 80: error:\s+the\s+spec-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+the\s+body\s+of\s+a\s+statement|line 85: error:\s+the\s+spec-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+the\s+body\s+of\s+a\s+statement|line 90: error:\s+the\s+spec-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+the\s+body\s+of\s+a\s+statement|line 95: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 100: error:\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+written\s+with\s+another\s+attribute\s+that\s+has\s+spec-only\s+code|line 105: error:\s+expected\s+a\s+declaration|line 110: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 115: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 120: error:\s+the\s+spec-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+template|line 127: error:\s+the\s+spec-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+template|line 135: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition)
//match_regex:^1 error detected in the compilation
// 12/10/26  [GH #?]
//
// The argument of an attribute whose signature is "(D)" on a null statement directly in a block is scanned as the
// next statement of the block.  It has to be one expression statement or the declaration of one variable, and
// nothing else.  Every case has its own diagnostic at its own line.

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
#elif TEST_NUMBER == 20
// A using-directive.
void f19(int x) {
  [[edg::r_ghost(using namespace std)]];
}
#elif TEST_NUMBER == 21
// In the initialization statement of a for statement.
void f20(int x) {
  for ([[edg::r_ghost(int w20 = 1)]]; x; ) { }
}
#elif TEST_NUMBER == 22
// In a template.
template <class T> void f21(T x) {
  [[edg::r_ghost(int g21 = 0)]];
}
void g21() { f21(1); }
#elif TEST_NUMBER == 23
// In a member function of a class template.
template <class T> struct S22 {
  void m(T x) {
    [[edg::r_ghost(int g22 = 0)]];
  }
};
void g22() { S22<int>().m(1); }
#elif TEST_NUMBER == 24
// A structured binding.
struct P23 { int a; int b; };
void f23(P23 p) {
  [[edg::r_ghost(auto [a23, b23] = p)]];
}
#endif
