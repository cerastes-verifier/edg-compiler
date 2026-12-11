//type:fp
//options_all:--c++20 --instantiate=used
//remark:[GH #?] The arguments of the registered attributes of templates still name spec-only entities
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//cases:1
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// The contract of a function template and of a member of a class template names a spec-only variable and function
// (the arguments of registered attributes are spec-only code), also in the instances.  Like -names-ok it needs the
// lowering of the IL: the generator of C++ writes the arguments of a registered attribute, and a name that is
// spec-only is not in the code that it writes.

[[edg::r_ghost(constexpr int gv = 3)]];
[[edg::r_ghost(constexpr int gh(int n) { return n; })]];
template <class T> [[edg::r_pre(gv > 0)]] T f1(T x) { return x; }
template <class T> [[edg::r_pre(gh(sizeof(T)) > 0)]] T f2(T x) { return x; }
template <class T> struct S { [[edg::r_pre(gv > 0)]] T m(T x) { return x; } };
int use(int x) {
  S<int> s;
  return f1(x) + f2(x) + s.m(x);
}
