//type:fp
//options_all:--c++20 --instantiate=used
//remark:[GH #?] A using-declaration of a set with a spec-only function leaves out the hidden friends in it
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:5
//match_regex:\A(?![\s\S]*error)
// 12/24/26  [GH #?]
//
// What stays accepted, and means what it means without the spec-only code: a call of the using-declared name in a
// scope that has a function of the program of that name (the friend left out is not found by normal lookup, only by
// argument-dependent lookup).

struct Tag { };

#if TEST_NUMBER == 1
// A function of the scope with the using-declaration: it is called, not the friend.
namespace N {
  struct h { };
  struct F { friend constexpr int h(long) { return 1; } };
  [[edg::r_ghost(void h(Tag t) { })]];
}
namespace M {
  constexpr int h(double) { return 2; }
  using N::h;
  static_assert(h(1L) == 2);
  template <class T> constexpr int g(T t) { return h(t); }
}
static_assert(M::g(1L) == 2);
namespace M2 {
  using M::h;
  static_assert(h(1.0) == 2);
}
#elif TEST_NUMBER == 2
// The same, with a using-directive in the named namespace.
namespace P { constexpr int h(int) { return 1; } }
namespace N {
  using namespace P;
  struct h { };
  struct F { friend constexpr int h(long) { return 1; } };
  [[edg::r_ghost(void h(Tag t) { })]];
}
namespace M {
  constexpr int h(double) { return 2; }
  using N::h;
  static_assert(h(1L) == 2);
}
#elif TEST_NUMBER == 3
// A set with a friend template and an enumeration of the name, in a block of a template.
namespace N {
  enum h { zz };
  struct F { template <class T> friend constexpr int h(T) { return 1; } };
  [[edg::r_ghost(void h(Tag t) { })]];
}
namespace M {
  constexpr int h(double) { return 2; }
  using N::h;
  static_assert(h(1) == 2);
  template <class T> constexpr bool r(T t) { return requires { h(t); }; }
  static_assert(!r("a"));
}
#elif TEST_NUMBER == 4
// A set with a spec-only function, a friend and a function of the program: the program's function is called.  (The
// front end's own using-declaration of such a set without the spec-only function makes the friend visible.)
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
#elif TEST_NUMBER == 5
// Argument-dependent lookup finds the friend that the using-declaration leaves out.
namespace N {
  struct B { };
  struct h { char a[7]; constexpr h(B) : a() { } };
  struct F : B { friend constexpr int h(const F &) { return 4; } };
  [[edg::r_ghost(void h(Tag t) { })]];
}
namespace M {
  constexpr int h(double) { return 2; }
  using N::h;
  static_assert(h(N::F()) == 4);
}
#endif
