//type:fp
//options_all:--c++20
//remark:[GH #?] What stays accepted of what spec-only code declares
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// Spec-only code that declares an entity of its own (the position of the entity's declaration is that of the
// declarator): functions and variables in every form that item 14 accepts, an overload of a function that exists, a
// name of the same entity in another namespace, through a macro.

#define G(x) x
#if TEST_NUMBER == 1
struct Tag { };
int h(long) { return 1; }
namespace M { int v = 1; int h(int x) { return x + 1; } }
[[edg::r_ghost(void h(Tag t) { })]];
[[edg::r_ghost(G(int g1 = 0))]];
[[edg::r_ghost(G(void G(lem1)(int) { }))]];
[[edg::r_ghost(auto lem2(int x) -> int { return x; })]];
[[edg::r_ghost(constexpr int lem3(int x) { return x; })]];
[[edg::r_ghost(bool operator==(Tag, Tag) { return true; })]];
[[edg::r_ghost(inline int lem4(int x) { return x; })]];
[[edg::r_ghost(static int lem5(int x) { return x; })]];
[[edg::r_ghost(int lem6(int x = 3, ...) { return x; })]];
[[edg::r_ghost(int lem7(int x) noexcept { return x; })]];
[[edg::r_ghost(auto lem8(int x) { return x; })]];
[[edg::r_ghost(int g2[3])]];
[[edg::r_ghost(int (*g3)(int) = nullptr)]];
[[edg::r_ghost(int &g4 = g1)]];
[[edg::r_ghost(const int g5 = 5)]];
[[edg::r_ghost(auto g6 = 1.5)]];
[[edg::r_ghost(int lem9(int x) { struct L { int m() { return 1; } }; return L().m(); })]];
int real() { return h(1L) + M::h(1) + M::v; }
#elif TEST_NUMBER == 2
// The same names in the namespaces around, and the names of the real entities of other namespaces.
int v = 1;
namespace M {
  int v = 2;
  [[edg::r_ghost(int v2 = 0)]];
  [[edg::r_ghost(int h(int) { return 0; })]];
}
namespace { [[edg::r_ghost(int g7 = 0)]]; }
inline namespace Q { [[edg::r_ghost(int g8 = 0)]]; }
namespace N { [[edg::r_ghost(int v = 5)]]; }
int real() { return v + M::v; }
#elif TEST_NUMBER == 3
// A ghost local of a block with the name of a variable of the code around (it hides it; real code before does not see it).
int g9 = 1;
int f(int x) {
  int a = g9;
  [[edg::r_ghost(int b = x)]];
  { [[edg::r_ghost(int c = b + 1)]]; [[edg::r_ghost(c = c + 1)]]; }
  return a;
}
#endif
