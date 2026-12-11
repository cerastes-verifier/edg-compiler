//type:fp
//options_all:--c++20 --instantiate=used
//remark:[GH #?] The names of spec-only entities in spec-only code and in the arguments of registered attributes
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//cases:4
//match_regex:\A(?![\s\S]*error)
// 12/10/26  [GH #?]
//
// What is accepted: a name in spec-only code (a lemma that calls an earlier one, a ghost local that is read and
// written, a sizeof) and in the arguments of registered attributes (the test attributes edg::r_pre, edg::r_post
// and edg::r_stmt); and an ordinary entity with the same name in another scope.

#if TEST_NUMBER == 1
// The names in spec-only code, and in registered attributes.
[[edg::r_ghost(int gv1 = 3)]];
[[edg::r_ghost(void lem1(int n) { int k = n + gv1; k = k; })]];
[[edg::r_ghost(void lem2(int n) { lem1(n); })]];
void f1(int a) [[edg::r_pre(a > gv1)]] {
  [[edg::r_ghost(int g = a + gv1)]];
  [[edg::r_ghost(lem2(g))]];
  [[edg::r_ghost(g = g + 1)]];
  [[edg::r_ghost(sizeof(g))]];
  a = a + 1;
}
#elif TEST_NUMBER == 2
// A name in the argument of a statement attribute and of a function attribute.
[[edg::r_ghost(int gv2 = 3)]];
int f2(int a) [[edg::r_pre(a > gv2), edg::r_post(r, r > gv2)]];
int f2b(int a) [[edg::r_post(r, r > gv2)]] { return a; }
void f2c(int a) {
  [[edg::r_stmt(a > gv2)]] while (a > 0) { --a; }
}
#elif TEST_NUMBER == 3
// A name in the arguments of the attributes of a function template and of a member of a class template, and their instances.
[[edg::r_ghost(int gv4 = 3)]];
template <class T> int ft4(T x) [[edg::r_pre(x > gv4), edg::r_post(r, r > gv4)]] { return x; }
template <class T> struct C4 { int m(T x) [[edg::r_pre(x > gv4)]]; };
template <class T> int C4<T>::m(T x) [[edg::r_pre(x > gv4)]] { return x; }
int use4() {
  C4<int> c;
  return ft4(1) + c.m(2);
}
#elif TEST_NUMBER == 4
// An ordinary variable and function with the same name in another scope.
[[edg::r_ghost(int gv3 = 3)]];
struct S3 { int gv3; };
void f3(S3 s) { int x = s.gv3; (void)x; }
namespace N3 { int gv3 = 1; void use() { gv3 = 2; } }
#endif
