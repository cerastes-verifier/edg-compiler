//type:fp
//options_all:--c++20 --instantiate=used
//remark:[GH #?] Declarations without linkage in spec-only code, and declarations with linkage in code next to it
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:1
//match_regex:\A(?![\s\S]*error)
// 12/24/26  [GH #?]
//
// Accepted: locals, a static local, a typedef and a local class of a lemma and of a lambda in the argument of an
// attribute; the declarations with linkage in the blocks of code, also next to spec-only code; and a function declared
// in a lambda in the argument of an attribute of a template (scanned again for each instance).

[[edg::r_ghost(void l1(int q) {
  int a = q; static int b; typedef int T; T c = a;
  struct S { int m; int f() const { return m; } };
  S s{c}; b = s.f();
})]];
int g(int x) [[edg::r_pre([] { int a = 1; static int b = 2; struct S { int m; }; return a + b + S{0}.m > 0; }())]];
int h(int x) {
  extern int v;
  int f(int);
  [[edg::r_ghost(int y = 1)]];
  return f(v);
}

#if TEST_NUMBER == 1
extern int v;
int f(int);
int u() { return h(1); }
#endif
