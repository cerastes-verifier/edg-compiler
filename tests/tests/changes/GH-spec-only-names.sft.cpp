//type:fn
//options_all:--c++20 --instantiate=used
//remark:[GH #?] The name of a spec-only entity cannot be used in code
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:28
//match_regex:(line 19: error:\s+variable\s+"g1"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 25: error:\s+variable\s+"g2"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 31: error:\s+variable\s+"g3"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 37: error:\s+function\s+"lem4(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 43: error:\s+function\s+"lem5(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 49: error:\s+function\s+"lem6(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 55: error:\s+variable\s+"g7"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 61: error:\s+variable\s+"g8"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 67: error:\s+variable\s+"g9"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 72: error:\s+variable\s+"gv10"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 76: error:\s+variable\s+"gv11"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 82: error:\s+function\s+"lem12(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 87: error:\s+function\s+"lem13(\(.*\))?"\s+is\s+spec-only:\s+it\s+cannot\s+be\s+declared\s+again\s+in\s+code|line 91: error:\s+variable\s+"gv14(\(.*\))?"\s+is\s+spec-only:\s+it\s+cannot\s+be\s+declared\s+again\s+in\s+code|line 95: error:\s+function\s+"lem15(\(.*\))?"\s+has\s+already\s+been\s+defined|line 101: error:\s+function\s+"lem16(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 108: error:\s+variable\s+"g17"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 115: error:\s+variable\s+"g18"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 121: error:\s+variable\s+"g19"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 127: error:\s+variable\s+"g20"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 133: error:\s+function\s+"lem21(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 140: error:\s+variable\s+"g22"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 147: error:\s+function\s+"lem23(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 156: error:\s+function\s+"lem24(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 162: error:\s+function\s+"lem25(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 169: error:\s+variable\s+"gv26"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 175: error:\s+variable\s+"g27"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code|line 182: error:\s+variable\s+"g29"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code)
//match_regex:^1 error detected in the compilation
// 12/10/26  [GH #?]
//
// The name of a function or variable that spec-only code declares can only be used in spec-only code and in the
// arguments of registered attributes, in every context, the unevaluated and constant ones included (the check is
// where the front end builds the expression, so the context does not matter).  A declaration in code of an
// entity that is spec-only is an error.  Every case has its own diagnostic at its own line.

#if TEST_NUMBER == 1
// sizeof of a ghost local.
void f1() {
  [[edg::r_ghost(int g1 = 0)]];
  unsigned long z = sizeof g1; (void)z;
}
#elif TEST_NUMBER == 2
// A read of a ghost local.
void f2() {
  [[edg::r_ghost(int g2 = 0)]];
  int y = g2; (void)y;
}
#elif TEST_NUMBER == 3
// A write of a ghost local.
void f3() {
  [[edg::r_ghost(int g3 = 0)]];
  g3 = 1;
}
#elif TEST_NUMBER == 4
// A call of a lemma.
[[edg::r_ghost(void lem4(int n) { })]];
void f4() {
  lem4(1);
}
#elif TEST_NUMBER == 5
// The address of a lemma.
[[edg::r_ghost(void lem5(int n) { })]];
void f5() {
  void (*p)(int) = &lem5; (void)p;
}
#elif TEST_NUMBER == 6
// The name of a lemma as a function pointer value.
[[edg::r_ghost(void lem6(int n) { })]];
void f6() {
  void (*p)(int) = lem6; (void)p;
}
#elif TEST_NUMBER == 7
// An array bound.
void f7() {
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
void f9() {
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
void f11(int x = gv11);
#elif TEST_NUMBER == 12
// Overload resolution that would choose the spec-only function.
[[edg::r_ghost(void lem12(int n) { })]];
void lem12(long);
void f12() {
  lem12(1);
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
void f16() {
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
// A lambda capture of a ghost local.
void f18() {
  [[edg::r_ghost(int g18 = 0)]];
  auto l = [g18] { return 1; }; (void)l;
}
#elif TEST_NUMBER == 19
// The body of a lambda.
void f19() {
  [[edg::r_ghost(int g19 = 0)]];
  auto l = [&] { return g19; }; (void)l;
}
#elif TEST_NUMBER == 20
// decltype of a ghost local.
void f20() {
  [[edg::r_ghost(int g20 = 0)]];
  decltype(g20) w = 0; (void)w;
}
#elif TEST_NUMBER == 21
// noexcept of a call of a lemma.
[[edg::r_ghost(void lem21(int n) { })]];
void f21() {
  bool b = noexcept(lem21(1)); (void)b;
}
#elif TEST_NUMBER == 22
// A template argument.
template <unsigned long N> struct X22 { };
void f22() {
  [[edg::r_ghost(int g22 = 0)]];
  X22<sizeof(g22)> x; (void)x;
}
#elif TEST_NUMBER == 23
// A call of a lemma through a using-declaration.
[[edg::r_ghost(void lem23(int n) { })]];
void f23() {
  using ::lem23;
  lem23(1);
}
#elif TEST_NUMBER == 24
// A call that argument-dependent lookup resolves to a lemma.
namespace N24 { struct T24 { }; }
[[edg::r_ghost(void lem24(N24::T24 t) { })]];
namespace N24 { }
void f24() {
  N24::T24 t;
  lem24(t);
}
#elif TEST_NUMBER == 25
// A call in a function template (found when the template is instantiated).
[[edg::r_ghost(void lem25(int n) { })]];
template <class T> void t25(T x) {
  lem25(x);
}
void f25() { t25(1); }
#elif TEST_NUMBER == 26
// A member function body.
[[edg::r_ghost(int gv26 = 1)]];
struct S26 {
  int m() { return gv26; }
};
#elif TEST_NUMBER == 27
// if constexpr.
void f27() {
  [[edg::r_ghost(int g27 = 0)]];
  if constexpr (sizeof(g27) == 4) { }
}
#elif TEST_NUMBER == 28
// A ghost local of a class type in sizeof.
struct S29 { };
void f29() {
  [[edg::r_ghost(S29 g29 = S29())]];
  unsigned long z = sizeof(g29); (void)z;
}
#endif
