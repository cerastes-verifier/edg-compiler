//type:fp
//options_all:--c++20 --instantiate=used
//remark:[GH #?] Using-declarations of names that the program has without the spec-only code
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:\A(?![\s\S]*error)
// 12/24/26  [GH #?]
//
// What stays accepted: a set that has a function of the program (its uses are checked), and a name whose class is
// still there without the spec-only code.

struct Tag { };

#if TEST_NUMBER == 1
// A mixed set, in a namespace and in a block.
namespace N {
  constexpr int h(long) { return 1; }
  [[edg::r_ghost(void h(Tag t) { })]];
}
namespace M {
  using N::h;
  static_assert(h(1L) == 1);
}
constexpr int f() {
  using N::h;
  return h(1L);
}
static_assert(f() == 1);
[[edg::r_ghost(void user() { M::h(Tag()); })]];
#elif TEST_NUMBER == 2
// A class and a spec-only function of the same name.
namespace N {
  struct g { int v; };
  [[edg::r_ghost(void g(Tag t) { })]];
}
using N::g;
struct g x = { 1 };
#endif
