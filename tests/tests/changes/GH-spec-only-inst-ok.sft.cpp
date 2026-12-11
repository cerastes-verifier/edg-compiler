//type:fp
//options_all:--c++20 --instantiate=used
//remark:[GH #?] What stays accepted of the templates that spec-only code instantiates
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// Spec-only code can use templates of the program: a ghost statement that instantiates a constexpr function, a function
// with a deduced return type, a class or a variable template is not refused for the statements of the instantiation
// (the code was counted as having more than one statement), and the arguments of registered attributes of templates
// still name spec-only entities.

#if TEST_NUMBER == 1
template <class T> constexpr T twice(T x) { return x + x; }
template <class T> auto id(T x) { return x; }
template <class T> struct Box { T v; int m() { int a = 1; int b = 2; return a + b; } };
template <class T> constexpr T vt = T(7);
template <class T> auto ids(T x) { int a = 1; int b = 2; return x + a + b; }
int f(int x) {
  [[edg::r_ghost(int g1 = twice(3))]];
  [[edg::r_ghost(int g2 = id(3))]];
  [[edg::r_ghost(unsigned long g3 = sizeof(Box<int>))]];
  [[edg::r_ghost(int g4 = vt<int>)]];
  [[edg::r_ghost(int g5 = ids(4))]];
  [[edg::r_ghost(int g6 = Box<int>{1}.m())]];
  return twice(x) + id(x);
}
#elif TEST_NUMBER == 2
template <class T> constexpr T twice(T x) { return x + x; }
template <class T> struct Box { static constexpr int k = 3; };
[[edg::r_ghost(constexpr int gv = twice(2))]];
[[edg::r_ghost(int gb = Box<int>::k)]];
[[edg::r_ghost(void lem(int n) { int a = twice(n); int b = Box<long>::k; })]];
int real() { return twice(1) + Box<int>::k; }
#elif TEST_NUMBER == 3
[[edg::r_ghost(constexpr int gv = 3)]];
[[edg::r_ghost(constexpr int gh(int n) { return n; })]];
template <class T> [[edg::r_pre(gv > 0)]] T f1(T x) { return x; }
template <class T> [[edg::r_pre(gh(sizeof(T)) > 0)]] T f2(T x) { return x; }
template <class T> struct S { [[edg::r_pre(gv > 0)]] T m(T x) { return x; } };
int use(int x) {
  S<int> s;
  return f1(x) + f2(x) + s.m(x);
}
#endif
