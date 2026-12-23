//type:rp
//options_all:--c++20
//remark:[GH #?] The C++ generator closes an attribute group that ends in a registered attribute
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/23/26  [GH #?]
//
// Registered attributes are not written into the code that the C++ generator
// writes.  A group of "[[...]]" that ends in one has to be closed all the
// same, and a "using" prefix that only registered attributes follow is not
// written.  Each form is on a first declaration and on a redeclaration.

// Last in a mixed group.
[[maybe_unused, edg::r_pre(true)]] void a();
[[maybe_unused, edg::r_pre(true)]] void a() {}
// First.
[[edg::r_pre(true), maybe_unused]] void b();
[[edg::r_pre(true), maybe_unused]] void b() {}
// In the middle.
[[maybe_unused, edg::r_pre(true), nodiscard]] int c();
[[maybe_unused, edg::r_pre(true), nodiscard]] int c() { return 0; }
// Alone.
[[edg::r_pre(true)]] void d();
[[edg::r_pre(true)]] void d() {}
// A "using" prefix with only registered attributes.
[[using edg: r_pre(true)]] void e();
[[using edg: r_pre(true)]] void e() {}
[[using edg: r_pre(true), r_pre2(true)]] void f();
[[using edg: r_pre(true), r_pre2(true)]] void f() {}
// Other positions.
void g [[maybe_unused, edg::r_pre(true)]] ();
void g [[maybe_unused, edg::r_pre(true)]] () {}
void h() [[edg::r_pre(true)]];
void h() [[edg::r_pre(true)]] {}
struct S {
  [[maybe_unused, edg::r_pre(true)]] void m();
  [[using edg: r_pre(true)]] void n();
};
void S::m() {}
void S::n() {}

int main() {
  S s;
  a();
  b();
  int r = c();
  d();
  e();
  f();
  g();
  h();
  s.m();
  s.n();
  return r;
}
