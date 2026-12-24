//type:fp
//options_all:--c++20 --clang_version=210108 --instantiate=used
//remark:[GH #?] Generic lambdas that spec-only code does not have
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//match_regex:\A(?![\s\S]*error)
// 12/24/26  [GH #?]
//
// What stays accepted: a generic lambda of real code, in the argument of an attribute of real code, and in a template
// that spec-only code instantiates; and a lambda of spec-only code that is not generic (an "auto" return type is
// not a parameter).

auto lam = [](auto x) { return x; };
void g(int x) [[edg::r_pre([](auto v) { return v > 0; }(x))]] { (void)lam(x); }
template <class T> constexpr int twice(T t) { return [](auto x) { return x + x; }(t); }
[[edg::r_ghost(void lemma(int q) {
  auto z = [](int x) -> auto { return x; };
  (void)z(q);
  (void)twice(q);
  (void)lam(q);
})]];
void user() {
  [[edg::r_ghost(int n = twice(2))]];
}
