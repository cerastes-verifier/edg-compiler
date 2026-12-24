//type:fp
//options_all:--c++20 --instantiate=used
//remark:[GH #?] A using-declaration of a set with a spec-only function, a hidden friend and a function of the program
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//match_regex:\A(?![\s\S]*error)
// 12/24/26  [GH #?]
//
// A set with a spec-only function, a friend and a function of the program: the program's function is called.  (The
// front end's own using-declaration of such a set without the spec-only function makes the friend visible.)  Not run
// with the C++ generating back end: the generated C++ has no spec-only code, and the front end's own
// using-declaration reads the set otherwise there, so that the code that it generates does not compile with this
// front end.

struct Tag { };

namespace N {
  [[edg::r_ghost(void h(Tag t) { })]];
  constexpr int h(char *) { return 3; }
  struct F { friend constexpr int h(long) { return 1; } };
}
namespace M {
  constexpr int h(double) { return 2; }
  using N::h;
  static_assert(h(1L) == 2);
}
