//type:fp
//options:--c++20:--c++17:--c++23:--c++26
//options_all:--clang_version=210108
//remark:[GH #?] Structured bindings of real code, and of the bodies of spec-only functions, are accepted
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/23/26  [GH #?]
//
// Spec-only code declares one variable, which real structured bindings can follow and name; a structured binding in the
// body of a spec-only function or of a lambda of spec-only code is local to the body.
//
int arr[2] = {1, 2};
[[edg::r_ghost(auto x = arr[0])]];
auto [c, d] = arr;
[[edg::r_ghost(void l() { int a[2] = {1, 2}; auto [e, f] = a; (void)e; (void)f; })]];
[[edg::r_ghost(int y = [] { int a[2] = {1, 2}; auto [p, q] = a; return p + q; }())]];
namespace N {
[[edg::r_ghost(const int& z = arr[1])]];
auto [u, v] = arr;
int g() { return u + v + c + d; }
}
int h() {
  [[edg::r_ghost(auto k = arr[0])]];
  auto [m, n] = arr;
  return m + n;
}
