//type:fn
//options_all:--c23
//remark:[GH #?] The name of a spec-only entity cannot be used in code in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:21
//match_regex:(line 17: error:\s+variable\s+"g1"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 23: error:\s+variable\s+"g2"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 29: error:\s+variable\s+"g3"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 35: error:\s+function\s+"lem4(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 41: error:\s+function\s+"lem5(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 47: error:\s+function\s+"lem6(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 53: error:\s+variable\s+"g7"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 59: error:\s+variable\s+"g8"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 65: error:\s+variable\s+"g9"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 70: error:\s+variable\s+"gv10"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 74: error:\s+variable\s+"gv11"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 80: error:\s+variable\s+"K12"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 85: error:\s+function\s+"lem13(\(.*\))?"\s+is\s+spec-only:\s+it\s+cannot\s+be\s+declared\s+again\s+in\s+code|line 89: error:\s+variable\s+"gv14(\(.*\))?"\s+is\s+spec-only:\s+it\s+cannot\s+be\s+declared\s+again\s+in\s+code|line 93: error:\s+function\s+"lem15(\(.*\))?"\s+has\s+already\s+been\s+defined|line 99: error:\s+function\s+"lem16(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 106: error:\s+variable\s+"g17"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 113: error:\s+variable\s+"g18"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 119: error:\s+variable\s+"g19"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 126: error:\s+variable\s+"T20"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 132: error:\s+variable\s+"g21"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code)
//match_regex:^1 error detected in the compilation
// 12/10/26  [GH #?]
//
// The same as GH-spec-only-names in C23: _Generic, typeof, __builtin_constant_p, an enumerator and a typedef name
// hidden by a spec-only variable.

#if TEST_NUMBER == 1
// sizeof of a ghost local.
void f1(void) {
  [[edg::r_ghost(int g1 = 0)]];
  unsigned long z = sizeof g1; (void)z;
}
#elif TEST_NUMBER == 2
// A read of a ghost local.
void f2(void) {
  [[edg::r_ghost(int g2 = 0)]];
  int y = g2; (void)y;
}
#elif TEST_NUMBER == 3
// A write of a ghost local.
void f3(void) {
  [[edg::r_ghost(int g3 = 0)]];
  g3 = 1;
}
#elif TEST_NUMBER == 4
// A call of a lemma.
[[edg::r_ghost(void lem4(int n) { })]];
void f4(void) {
  lem4(1);
}
#elif TEST_NUMBER == 5
// The address of a lemma.
[[edg::r_ghost(void lem5(int n) { })]];
void f5(void) {
  void (*p)(int) = &lem5; (void)p;
}
#elif TEST_NUMBER == 6
// The name of a lemma as a function pointer value.
[[edg::r_ghost(void lem6(int n) { })]];
void f6(void) {
  void (*p)(int) = lem6; (void)p;
}
#elif TEST_NUMBER == 7
// An array bound.
void f7(void) {
  [[edg::r_ghost(int g7 = 0)]];
  int a[sizeof(g7)]; (void)a;
}
#elif TEST_NUMBER == 8
// A case label.
void f8(int x) {
  [[edg::r_ghost(int g8 = 0)]];
  switch (x) { case sizeof(g8): break; default: break; }
}
#elif TEST_NUMBER == 9
// A static assertion.
void f9(void) {
  [[edg::r_ghost(int g9 = 0)]];
  static_assert(sizeof(g9) == sizeof(int), "");
}
#elif TEST_NUMBER == 10
// A ghost variable at file scope in an initializer.
[[edg::r_ghost(int gv10 = 3)]];
int use10 = gv10;
#elif TEST_NUMBER == 11
// A ghost variable in the default argument of a function.
[[edg::r_ghost(int gv11 = 3)]];
int use11 = sizeof(gv11);
#elif TEST_NUMBER == 12
// A ghost variable hides an enumerator in an array bound.
enum { K12 = 1 };
void f12(void) {
  [[edg::r_ghost(int K12 = 0)]];
  int a[K12]; (void)a;
}
#elif TEST_NUMBER == 13
// An ordinary declaration of a spec-only function.
[[edg::r_ghost(void lem13(int n) { })]];
void lem13(int);
#elif TEST_NUMBER == 14
// An ordinary declaration of a spec-only variable.
[[edg::r_ghost(int gv14 = 1)]];
extern int gv14;
#elif TEST_NUMBER == 15
// An ordinary definition of a spec-only function is the redefinition that it is.
[[edg::r_ghost(void lem15(int n) { })]];
void lem15(int n) { }
#elif TEST_NUMBER == 16
// A ghost variable in a function pointer initializer of a call.
[[edg::r_ghost(void lem16(int n) { })]];
void g16(void (*p)(int)) { }
void f16(void) {
  g16(lem16);
}
#elif TEST_NUMBER == 17
// The name used in an expression in a nested block.
void f17(int x) {
  [[edg::r_ghost(int g17 = 0)]];
  if (x) {
    x = g17;
  }
}
#elif TEST_NUMBER == 18
// _Generic of a ghost local.
void f18(void) {
  [[edg::r_ghost(int g18 = 0)]];
  int y = _Generic(g18, int: 1, default: 2); (void)y;
}
#elif TEST_NUMBER == 19
// typeof of a ghost local.
void f19(void) {
  [[edg::r_ghost(int g19 = 0)]];
  typeof(g19) w = 0; (void)w;
}
#elif TEST_NUMBER == 20
// A ghost variable hides a typedef name in sizeof.
typedef int T20;
void f20(void) {
  [[edg::r_ghost(int T20 = 0)]];
  unsigned long z = sizeof(T20); (void)z;
}
#elif TEST_NUMBER == 21
// __builtin_constant_p of a ghost local.
void f21(void) {
  [[edg::r_ghost(int g21 = 0)]];
  int y = __builtin_constant_p(g21); (void)y;
}
#endif
